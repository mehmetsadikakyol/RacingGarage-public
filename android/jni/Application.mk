NDK_TOOLCHAIN_VERSION := 4.6
APP_OPTIM := release
APP_PLATFORM := android-9
#APP_STL := stlport_static
APP_STL := gnustl_shared
#APP_ABI := armeabi armeabi-v7a x86 mips
APP_ABI := x86 armeabi-v7a
APP_CPPFLAGS += -fexceptions -frtti

                     
   