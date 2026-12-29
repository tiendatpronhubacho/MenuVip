# ============================================================
#  FF VN OB56 Menu (1.135.1) - Theos tweak (rootless)
#  Build local :  make package
#  Build GitHub:  .github/workflows/build.yml (macOS runner)
# ============================================================

ARCHS = arm64
TARGET := iphone:clang:latest:14.0
DEBUG = 0
FINALPACKAGE = 1
FOR_RELEASE = 1
THEOS_PACKAGE_SCHEME = rootless

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = ffvnmenu

SECURITY_FLAGS = -fvisibility=hidden -fno-rtti -O3

WARN_FLAGS = -Wall -Wno-unused-variable -Wno-unused-function -Wno-unused-value

# -include stddef.h: oxorany.h dùng size_t nhưng không tự include
$(TWEAK_NAME)_CCFLAGS = -std=c++17 -include stddef.h $(SECURITY_FLAGS) $(WARN_FLAGS) -I./JRMemory
$(TWEAK_NAME)_CFLAGS  = -fobjc-arc $(SECURITY_FLAGS) $(WARN_FLAGS) -I./JRMemory

$(TWEAK_NAME)_FRAMEWORKS = UIKit Foundation Security QuartzCore CoreGraphics CoreText AVFoundation Accelerate GLKit SystemConfiguration GameController Metal MetalKit

# Dobby (H5hook.h) + JRMemory
$(TWEAK_NAME)_LDFLAGS += Other/libdobby_fixed.a -F./JRMemory -framework JRMemory

$(TWEAK_NAME)_FILES = ImGuiDrawView.mm \
                      $(wildcard Backend/*.mm) \
                      oxorany/oxorany.cpp \
                      $(wildcard Esp/*.mm) \
                      $(wildcard Esp/*.m) \
                      $(wildcard IMGUI/*.cpp) \
                      $(wildcard IMGUI/*.mm)

include $(THEOS_MAKE_PATH)/tweak.mk

# Copy dylib ra packages/dylib sau khi build (tiện lấy file .dylib riêng để chèn vào IPA)
after-all::
	@mkdir -p packages/dylib
	@cp -f $(THEOS_OBJ_DIR)/$(TWEAK_NAME).dylib packages/dylib/ 2>/dev/null || true
