#include <cmath>
#include <string_view>

#include "aspect_ratio.h"
#include "check.h"

using namespace crackdown;

namespace {

bool Same(WindowSize a, WindowSize b) {
  return a.width == b.width && a.height == b.height;
}

WindowSize Scaled(WindowSize size, int scale) {
  return {size.width * scale, size.height * scale};
}

void TestDefaultAndParsing() {
  CHECK(ParseAspectRatio("16:9") == AspectRatio::k16x9);
  CHECK(ParseAspectRatio("") == AspectRatio::k16x9);
  CHECK(ParseAspectRatio("16:9 Original") == AspectRatio::k16x9);
  CHECK(ParseAspectRatio("21") == AspectRatio::k16x9);
  CHECK(ParseAspectRatio("21:9") == AspectRatio::k21x9);
  CHECK(ParseAspectRatio("5:4") == AspectRatio::k5x4);
  for (const AspectRatioInfo& info : kAspectRatios) {
    CHECK(ParseAspectRatio(info.key) == info.aspect);
  }
}

void TestSixteenNineOriginalIsNoOp() {
  CHECK(!PinnedVideoMode(AspectRatio::k16x9));
  CHECK(!CameraAspectOverride(AspectRatio::k16x9));
  CHECK(Same(RenderPicture(AspectRatio::k16x9), {1280, 720}));
}

void TestRenderPictures() {
  CHECK(CanvasWidth(AspectRatio::k16x10) == 1152);
  CHECK(CanvasWidth(AspectRatio::k21x9) == 1680);
  CHECK(CanvasWidth(AspectRatio::k32x9) == 2560);
  CHECK(CanvasWidth(AspectRatio::k4x3) == 960);
  CHECK(CanvasWidth(AspectRatio::k5x4) == 896);
  for (const AspectRatioInfo& info : kAspectRatios) {
    CHECK(CanvasWidth(info.aspect) % kCanvasWidthStep == 0);
  }

  CHECK(Same(RenderPicture(AspectRatio::k21x9), {1680, 720}));
  CHECK(Same(Scaled(RenderPicture(AspectRatio::k21x9), 2), {3360, 1440}));
  CHECK(Same(Scaled(RenderPicture(AspectRatio::k21x9), 3), {5040, 2160}));
  CHECK(Same(Scaled(RenderPicture(AspectRatio::k21x9), 4), {6720, 2880}));
  CHECK(Same(Scaled(RenderPicture(AspectRatio::k16x10), 2), {2304, 1440}));
  CHECK(Same(RenderPicture(AspectRatio::k32x9), {2560, 720}));
}

void TestCameraAspects() {
  CHECK(*CameraAspectOverride(AspectRatio::k16x10) == 16.0 / 10.0);
  CHECK(*CameraAspectOverride(AspectRatio::k21x9) == 21.0 / 9.0);
  CHECK(*CameraAspectOverride(AspectRatio::k32x9) == 32.0 / 9.0);
  CHECK(*CameraAspectOverride(AspectRatio::k4x3) == 4.0 / 3.0);
  CHECK(std::abs(*CameraAspectOverride(AspectRatio::k5x4) - 5.0 / 4.0) < 0.01);
}

}  // namespace

int main() {
  TestDefaultAndParsing();
  TestSixteenNineOriginalIsNoOp();
  TestRenderPictures();
  TestCameraAspects();
  return check::Finish("aspect_ratio_tests");
}
