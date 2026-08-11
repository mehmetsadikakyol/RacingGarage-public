


include $(CLEAR_VARS)



LOCAL_MODULE    := msAPhysics

LOCAL_SRC_FILES := collisionTester.cpp physics.cpp vehicle.cpp PhyScene.cpp collisionManager.cpp VehicleManager.cpp SceneQuery.cpp WheelQueryResults.cpp VehiclePhy.cpp PhyUtils.cpp
 

LOCAL_LDLIBS    := -llog -lGLESv2
ifeq ($(TARGET_ARCH),x86)
LOCAL_CFLAGS := -malign-double 
LOCAL_LDLIBS    += -Wl,--start-group $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libLowLevel.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libLowLevelCloth.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3CharacterKinematic.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3Common.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3Cooking.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3Extensions.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysX3Vehicle.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysXProfileSDK.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPhysXVisualDebuggerSDK.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPvdRuntime.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libPxTask.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libSceneQuery.a $(LOCAL_PATH)/../../libphysx/Lib/android16x86/libSimulationController.a  -Wl,--end-group
LOCAL_LDLIBS    += -Wl,--no-undefined -Wl,-z,noexecstack   
else
LOCAL_CFLAGS := -march=armv7-a -mfpu=vfpv3-d16 -marm -mfloat-abi=softfp -mthumb-interwork
LOCAL_LDLIBS    += -Wl,--start-group $(LOCAL_PATH)/../../libphysx/Lib/android16/libLowLevel.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libLowLevelCloth.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3CharacterKinematic.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3Common.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3Cooking.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3Extensions.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysX3Vehicle.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysXProfileSDK.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libPhysXVisualDebuggerSDK.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libPvdRuntime.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libPxTask.a 
LOCAL_LDLIBS    += $(LOCAL_PATH)/../../libphysx/Lib/android16/libSceneQuery.a $(LOCAL_PATH)/../../libphysx/Lib/android16/libSimulationController.a  -Wl,--end-group
LOCAL_LDLIBS    += -Wl,--no-undefined -Wl,-z,noexecstack    
endif


 
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libphysx/src/Android/foundation/include $(LOCAL_PATH)/../../libphysx/include/Android 
LOCAL_SHARED_LIBRARIES := libzip msAGraphics msAUtil
include $(BUILD_SHARED_LIBRARY)
 