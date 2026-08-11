


include $(CLEAR_VARS)
LOCAL_MODULE    := msAGui
LOCAL_CFLAGS    := -Werror
LOCAL_SRC_FILES :=  baseComponent.cpp image.cpp button.cpp label.cpp guiManager.cpp tapButton.cpp ProgressBar.cpp
LOCAL_LDLIBS    := -llog -lGLESv2 
#LOCAL_STATIC_LIBRARIES := msAGraphics msAUtil
LOCAL_SHARED_LIBRARIES := libzip msAGraphics msAUtil
include $(BUILD_SHARED_LIBRARY)


