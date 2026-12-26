export THEOS=/home/mikeios/theos/
TARGET := iphone:clang:latest:15.0
INSTALL_TARGET_PROCESSES = SpringBoard freefireth
THEOS_PACKAGE_SCHEME = rootless
ARCHS = arm64

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = Monite

crypto_src = $(wildcard crypto/*.c)
menu_src = $(wildcard Menu/*.mm)

Monite_FILES = Cheat/Offsets.cpp teste.mm Menu/OSCompat.mm WSClient.mm Cheat/patch.mm MoniteNetwork.mm Icons.m WSLightCrypto.m $(crypto_src) $(menu_src)
Monite_CFLAGS += -fobjc-arc \
                 -I$(THEOS_PROJECT_DIR) \
                 -I$(THEOS_PROJECT_DIR)/curl/Headers
Monite_CXXFLAGS += -fexceptions -DJSON_NOEXCEPTION -DMONO_FORCE_NO_EXCEPTIONS \
                   -I$(THEOS_PROJECT_DIR) \
                   -I$(THEOS_PROJECT_DIR)/curl/Headers

Monite_LDFLAGS += Bypass/MoniteAPI.a curl/curl -lz -lc++ -lobjc -lSystem -lresolv

Monite_CCFLAGS = -std=gnu++17 -fno-rtti -DNDEBUG
Monite_CFLAGS  += -Wno-deprecated-declarations -Wno-unused-variable -Wno-unused-value -fno-modules

ADDITIONAL_CFLAGS    += -Os -ffunction-sections -fdata-sections -fvisibility=hidden -fvisibility-inlines-hidden -fno-rtti
ADDITIONAL_OBJCFLAGS += -fobjc-arc
ADDITIONAL_LDFLAGS   += -Wl,-dead_strip -Wl,-x -Wl,-S -Wl,-no_function_starts -Wl,-no_data_in_code_info

include $(THEOS_MAKE_PATH)/tweak.mk
