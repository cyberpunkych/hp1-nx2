#!/usr/bin/env bash
# Cross-compile Flipendo for Switch 2 and package Flipendo-Switch2.nro.
# Requires Docker image ounce-devkit:latest. Does not ship SDK credentials.
# Optional USB capture: place nx2-capture-sdk next to this repository.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/../.." && pwd)"
BUILD_NAME="${SWITCH2_BUILD:-build-switch2}"
IMAGE="${OUNCE_DEVKIT_IMAGE:-ounce-devkit:latest}"
LOG="$ROOT/${BUILD_NAME}.console.log"
DIAG="${FLIPENDO_SWITCH2_DIAG:-ON}"
PARENT="$(cd "$ROOT/.." && pwd)"
SDK_HOST="${FLIPENDO_NX2_SDK_HOST:-$PARENT/nx2-capture-sdk}"

if ! docker image inspect "$IMAGE" >/dev/null 2>&1; then
	echo "build-switch2: docker image $IMAGE not found" >&2
	exit 1
fi

if [ ! -f "$ROOT/src/engine/CMakeLists.txt" ]; then
	git -C "$ROOT" submodule update --init src/engine
fi

NX2=OFF
DOCKER_SDK_ARGS=()
INNER_SDK=""
if [ "${FLIPENDO_NX2_CAPTURE:-auto}" = "OFF" ]; then
	NX2=OFF
elif [ -f "$SDK_HOST/src/usb_device.c" ]; then
	NX2=ON
	DOCKER_SDK_ARGS=(-v "$SDK_HOST:/work/nx2-capture-sdk")
	INNER_SDK=/work/nx2-capture-sdk
elif [ "${FLIPENDO_NX2_CAPTURE:-auto}" = "ON" ]; then
	echo "build-switch2: FLIPENDO_NX2_CAPTURE=ON but $SDK_HOST is missing" >&2
	exit 1
fi

MAIN_GIT="$(git -C "$ROOT" rev-parse --git-common-dir)"
MAIN_GIT="$(cd "$ROOT" && cd "$MAIN_GIT" && pwd)"

docker run --rm \
	--user "$(id -u):$(id -g)" \
	-e HOME=/tmp \
	-e SWITCH2_BUILD="$BUILD_NAME" \
	-e FLIPENDO_SWITCH2_DIAG="$DIAG" \
	-e FLIPENDO_NX2_CAPTURE="$NX2" \
	-e FLIPENDO_NX2_SDK="$INNER_SDK" \
	-v "$ROOT:$ROOT" \
	-v "$MAIN_GIT:$MAIN_GIT" \
	"${DOCKER_SDK_ARGS[@]}" \
	-w "$ROOT" \
	"$IMAGE" \
	bash tools/switch2/docker-switch2-build-inner.sh | tee "$LOG"

SWITCH2_BUILD="$BUILD_NAME" bash "$ROOT/tools/switch2/package-nro.sh"
echo "build-switch2: packaged dist/switch2/Flipendo-Switch2.nro"
echo "build-switch2: a rebuild will not necessarily match a published NRO hash"
