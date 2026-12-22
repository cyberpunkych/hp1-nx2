#include "flipendo_nx2_capture.h"

#if defined(FLIPENDO_SWITCH2) && defined(FLIPENDO_NX2_CAPTURE)

#include <vulkan/vulkan.h>
#include "nx2/capture.h"
#include "nx2/capture_vk.h"
#include "nx2/usb_device.h"
#include "nx2/video.h"
#include "Utils/Logger.h"

#include <cstdint>
#include <string>
#include <time.h>
#include <vector>

namespace
{
	bool g_started = false;
	bool g_usb = false;
	bool g_video = false;
	bool g_capReady = false;
	bool g_recorded = false;
	bool g_shotPending = false;
	bool g_loggedNoTransfer = false;
	uint64_t g_lastVideoNs = 0;
	size_t g_logPublished = 0;
	nx2_cap_vk g_cap{};
	std::vector<uint8_t> g_rgba;

	void Publish(const char* line)
	{
		if (!g_usb || !line || !line[0])
			return;
		nx2_usb_device_publish_log(line);
	}

	bool EnsureVideoSize(uint32_t width, uint32_t height)
	{
		if (width == 0 || height == 0)
			return false;
		if (g_video)
		{
			nx2_vid_status status{};
			nx2_vid_get_status(&status);
			if (status.width == width && status.height == height)
				return true;
		}
		if (nx2_vid_init(width, height) != 0)
		{
			g_video = false;
			return false;
		}
		g_video = true;
		return true;
	}

	bool EnsureCapture(VkPhysicalDevice physical, VkDevice device, uint32_t width, uint32_t height, VkFormat format)
	{
		if (g_capReady && g_cap.device == device && g_cap.extent.width == width && g_cap.extent.height == height && g_cap.format == format)
			return EnsureVideoSize(width, height);
		if (g_capReady)
		{
			nx2_cap_vk_shutdown(&g_cap);
			g_capReady = false;
		}
		VkExtent2D extent{ width, height };
		if (nx2_cap_vk_init(&g_cap, physical, device, extent, format) != 0)
			return false;
		g_capReady = true;
		return EnsureVideoSize(width, height);
	}

	bool ConvertFrame(const nx2_cap_frame& frame)
	{
		uint32_t bytes = frame.width * frame.height * 4u;
		g_rgba.resize(bytes);
		return nx2_cap_convert_rgba(&frame, g_rgba.data(), bytes) == 0;
	}

	void BitmapToRgba(int width, int height, const unsigned int* pixels)
	{
		uint32_t bytes = (uint32_t)width * (uint32_t)height * 4u;
		g_rgba.resize(bytes);
		for (int i = 0; i < width * height; i++)
		{
			// BitmapCanvas stores 0xAARRGGBB, which is BGRA in memory.
			uint32_t p = pixels[i];
			g_rgba[(size_t)i * 4u + 0] = (uint8_t)((p >> 16) & 0xff);
			g_rgba[(size_t)i * 4u + 1] = (uint8_t)((p >> 8) & 0xff);
			g_rgba[(size_t)i * 4u + 2] = (uint8_t)(p & 0xff);
			g_rgba[(size_t)i * 4u + 3] = (uint8_t)((p >> 24) & 0xff);
		}
	}

	uint64_t NowNs()
	{
		timespec ts{};
		clock_gettime(CLOCK_MONOTONIC, &ts);
		return (uint64_t)ts.tv_sec * 1000000000ull + (uint64_t)ts.tv_nsec;
	}

	bool WantStreamFrame()
	{
		uint64_t now;
		const uint64_t interval = 1000000000ull / (uint64_t)NX2_VID_FPS;
		if (!g_video || !nx2_vid_active() || !nx2_vid_can_accept())
			return false;
		now = NowNs();
		if (g_lastVideoNs != 0 && now - g_lastVideoNs < interval)
			return false;
		g_lastVideoNs = now;
		return true;
	}
}

void FlipendoNx2CaptureStart()
{
	if (g_started)
		return;
	g_started = true;
	if (nx2_usb_device_start(1280, 720) != 0)
		return;
	g_usb = true;
	if (nx2_vid_init(1280, 720) == 0)
		g_video = true;
	Publish("nx2 capture usb ready");
	FlipendoNx2CapturePumpLogs();
}

void FlipendoNx2CaptureStop()
{
	if (!g_started)
		return;
	FlipendoNx2CapturePumpLogs();
	if (g_capReady)
	{
		nx2_cap_vk_shutdown(&g_cap);
		g_capReady = false;
	}
	g_recorded = false;
	g_shotPending = false;
	if (g_video)
	{
		nx2_vid_record_stop(nullptr);
		nx2_vid_shutdown();
		g_video = false;
	}
	if (g_usb)
	{
		Publish("nx2 capture usb stop");
		nx2_usb_device_stop();
		g_usb = false;
	}
	g_started = false;
	g_logPublished = 0;
}

void FlipendoNx2CapturePublishLog(const char* line)
{
	Publish(line);
}

void FlipendoNx2CapturePumpLogs()
{
	if (!g_usb)
		return;
	const auto& log = Logger::Get()->GetLog();
	if (log.size() < g_logPublished)
		g_logPublished = 0;
	size_t index = 0;
	for (const LogMessageLine& line : log)
	{
		if (index++ < g_logPublished)
			continue;
		std::string text = line.Source.empty() ? line.Text : line.Source + ": " + line.Text;
		Publish(text.c_str());
	}
	g_logPublished = log.size();
}

void FlipendoNx2CaptureOnBitmap(int width, int height, const unsigned int* pixels)
{
	FlipendoNx2CapturePumpLogs();
	if (!g_usb || width <= 0 || height <= 0 || !pixels)
		return;

	int wantRgba = 0;
	bool shot = nx2_usb_device_take_shot_request(&wantRgba) != 0;
	bool stream = !shot && WantStreamFrame();
	if (!shot && !stream)
		return;
	if (stream && !EnsureVideoSize((uint32_t)width, (uint32_t)height))
		return;

	BitmapToRgba(width, height, pixels);
	if (shot)
		nx2_usb_device_submit_shot(g_rgba.data(), (uint32_t)width, (uint32_t)height);
	else
		nx2_vid_submit_rgba(g_rgba.data(), (uint32_t)width, (uint32_t)height);
}

void FlipendoNx2CaptureRecordPresent(void* physicalDevice, void* device, void* commandBuffer,
	void* image, unsigned width, unsigned height, unsigned format, int transferSrc)
{
	FlipendoNx2CapturePumpLogs();
	g_recorded = false;
	g_shotPending = false;
	if (!g_usb || !physicalDevice || !device || !commandBuffer || !image)
		return;

	int wantRgba = 0;
	bool shot = nx2_usb_device_take_shot_request(&wantRgba) != 0;
	bool stream = !shot && WantStreamFrame();
	if (!shot && !stream)
		return;

	if (!transferSrc)
	{
		if (!g_loggedNoTransfer)
		{
			Publish("nx2 capture swapchain lacks TRANSFER_SRC");
			g_loggedNoTransfer = true;
		}
		if (shot)
			nx2_usb_device_fail_shot(7, "swapchain lacks TRANSFER_SRC");
		return;
	}
	if (!EnsureCapture((VkPhysicalDevice)physicalDevice, (VkDevice)device, width, height, (VkFormat)format))
	{
		if (shot)
			nx2_usb_device_fail_shot(7, "capture init failed");
		return;
	}
	if (nx2_cap_vk_busy(&g_cap))
	{
		if (shot)
			nx2_usb_device_fail_shot(2, "capture busy");
		return;
	}
	if (nx2_cap_vk_record(&g_cap, (VkCommandBuffer)commandBuffer, (VkImage)image,
		VK_IMAGE_LAYOUT_PRESENT_SRC_KHR, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR) <= 0)
	{
		if (shot)
			nx2_usb_device_fail_shot(7, "capture record failed");
		return;
	}
	g_recorded = true;
	g_shotPending = shot;
}

void FlipendoNx2CaptureAfterGpu()
{
	if (!g_recorded)
	{
		FlipendoNx2CapturePumpLogs();
		return;
	}

	bool shot = g_shotPending;
	g_shotPending = false;
	g_recorded = false;
	// Flipendo waits its own submit fence. The SDK capture fence is not the
	// fence passed to that submit, so treat the staging copy as complete.
	g_cap.recorded = 0;
	g_cap.in_flight = 0;
	g_cap.ready = 1;

	nx2_cap_frame frame{};
	if (nx2_cap_vk_poll(&g_cap, &frame) != NX2_CAP_OK)
	{
		if (shot)
			nx2_usb_device_fail_shot(7, "capture readback failed");
		nx2_cap_vk_release(&g_cap);
		return;
	}
	if (shot)
	{
		if (!ConvertFrame(frame))
			nx2_usb_device_fail_shot(7, "capture readback failed");
		else
			nx2_usb_device_submit_shot(g_rgba.data(), frame.width, frame.height);
	}
	else if (g_video && nx2_vid_active())
	{
		// Keep convert and JPEG off the present thread. The worker converts BGRA.
		nx2_vid_submit_frame(frame.pixels, frame.width, frame.height, frame.pitch, (int)frame.format);
	}
	nx2_cap_vk_release(&g_cap);
	FlipendoNx2CapturePumpLogs();
}

#endif
