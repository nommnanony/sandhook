# 定义应用的ABI、平台、C++标准库类型等
APP_ABI := arm64-v8a
APP_PLATFORM := android-21
APP_STL := c++_static
APP_CPPFLAGS += -std=c++11
APP_OPTIM := release
APP_THIN_ARCHIVE := true
APP_PIE := true
R8_ENABLED := true
PROGUARD_ENABLED := true
NDK_DEBUG := 0

# 定义编译器和链接器标志
APP_CFLAGS += -fvisibility=hidden -ffunction-sections -fdata-sections
APP_LDFLAGS += -Wl,--gc-sections,--strip-all

# 定义ProGuard/R8规则文件路径（根据你的项目路径进行调整）
PROGUARD_RULES := $(LOCAL_PATH)/proguard-rules.pro

# 定义源文件和库文件路径（根据你的项目结构进行调整）
SOURCES := $(wildcard $(LOCAL_PATH)/src/*.cpp)
LIBS := -llog -landroid -lz

# 定义构建目标
LOCAL_MODULE := myapp
LOCAL_SRC_FILES := $(SOURCES)
LOCAL_LDLIBS := $(LIBS)

# 包含构建系统所需的Makefile片段
include $(BUILD_STATIC_LIBRARY)

# 如果需要构建动态库或可执行文件，可以添加相应的Makefile片段
# include $(BUILD_SHARED_LIBRARY)

# 如果需要启用ProGuard/R8混淆，确保在项目的build.gradle中配置
# android {
#      buildTypes {
#          release {
#              minifyEnabled true
#              proguardFiles getDefaultProguardFile('proguard-android-optimize.txt'), $(PROGUARD_RULES)
#          }
#      }
# }

# 注意：这个Makefile脚本是基于你之前提供的配置和常见的Android构建实践。
# 你可能需要根据你的具体项目需求和环境进行调整。