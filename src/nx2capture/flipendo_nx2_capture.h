#pragma once

// Flipendo play-build consumer of nx2-capture-sdk. The SDK stays a separate
// library. Calls are no-ops unless the Switch play build sets FLIPENDO_NX2_CAPTURE.

#if defined(FLIPENDO_SWITCH2) && defined(FLIPENDO_NX2_CAPTURE)

void FlipendoNx2CaptureStart();
void FlipendoNx2CaptureStop();
void FlipendoNx2CapturePublishLog(const char* line);
void FlipendoNx2CapturePumpLogs();
void FlipendoNx2CaptureOnBitmap(int width, int height, const unsigned int* pixels);

// Record a readback of the presented swapchain image. Call while the draw
// command buffer is still open and the image is in PRESENT_SRC.
void FlipendoNx2CaptureRecordPresent(void* physicalDevice, void* device, void* commandBuffer,
	void* image, unsigned width, unsigned height, unsigned format, int transferSrc);

// The submit that contained the recorded copy has finished on the GPU.
void FlipendoNx2CaptureAfterGpu();

#else

inline void FlipendoNx2CaptureStart() {}
inline void FlipendoNx2CaptureStop() {}
inline void FlipendoNx2CapturePublishLog(const char*) {}
inline void FlipendoNx2CapturePumpLogs() {}
inline void FlipendoNx2CaptureOnBitmap(int, int, const unsigned int*) {}
inline void FlipendoNx2CaptureRecordPresent(void*, void*, void*, void*, unsigned, unsigned, unsigned, int) {}
inline void FlipendoNx2CaptureAfterGpu() {}

#endif
