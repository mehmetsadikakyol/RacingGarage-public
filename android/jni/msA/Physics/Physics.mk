


include $(CLEAR_VARS)



LOCAL_MODULE    := msAPhysics

LOCAL_SRC_FILES := collisionTester.cpp physics.cpp vehicle.cpp PhyScene.cpp collisionManager.cpp VehicleManager.cpp SceneQuery.cpp WheelQueryResults.cpp VehiclePhy.cpp PhyUtils.cpp
 

LOCAL_LDLIBS    := -llog -lGLESv2
ifeq ($(TARGET_ARCH_ABI),x86)
LOCAL_CFLAGS := -malign-double
PHYSX_LIB_DIR := android16x86
PHYSX_LIBS := LowLevel LowLevelCloth PhysX3 PhysX3CharacterKinematic PhysX3Common PhysX3Cooking PhysX3Extensions PhysX3Vehicle PhysXProfileSDK PhysXVisualDebuggerSDK PvdRuntime PxTask SceneQuery SimulationController
else ifeq ($(TARGET_ARCH_ABI),armeabi-v7a)
LOCAL_CFLAGS := -march=armv7-a -mfpu=vfpv3-d16 -marm -mfloat-abi=softfp -mthumb-interwork
PHYSX_LIB_DIR := android16
PHYSX_LIBS := LowLevel LowLevelCloth PhysX3 PhysX3CharacterKinematic PhysX3Common PhysX3Cooking PhysX3Extensions PhysX3Vehicle PhysXProfileSDK PhysXVisualDebuggerSDK PvdRuntime PxTask SceneQuery SimulationController
else ifeq ($(TARGET_ARCH_ABI),arm64-v8a)
PHYSX_LIB_DIR := arm64-v8a
PHYSX_LIBS := LowLevel LowLevelAABB LowLevelCloth LowLevelDynamics LowLevelParticles PhysX PhysXCharacterKinematic PhysXCommon PhysXCooking PhysXExtensions PhysXVehicle PsFastXml PxFoundation PxPvdSDK PxTask SceneQuery SimulationController
else
PHYSX_LIB_DIR := x86_64
PHYSX_LIBS := LowLevel LowLevelAABB LowLevelCloth LowLevelDynamics LowLevelParticles PhysX PhysXCharacterKinematic PhysXCommon PhysXCooking PhysXExtensions PhysXVehicle PsFastXml PxFoundation PxPvdSDK PxTask SceneQuery SimulationController
endif
LOCAL_LDLIBS    += -Wl,--start-group $(foreach lib,$(PHYSX_LIBS),$(LOCAL_PATH)/../../libphysx/Lib/$(PHYSX_LIB_DIR)/lib$(lib).a) -Wl,--end-group
LOCAL_LDLIBS    += -Wl,--no-undefined -Wl,-z,noexecstack


 
ifeq ($(filter $(TARGET_ARCH_ABI),arm64-v8a x86_64),$(TARGET_ARCH_ABI))
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libphysx/include34/PhysX $(LOCAL_PATH)/../../libphysx/include34/PxShared $(LOCAL_PATH)/../../libphysx/include34/PxShared/foundation $(LOCAL_PATH)/../../libphysx/include34/PxSharedFoundationSrc
else
LOCAL_C_INCLUDES := $(LOCAL_PATH)/../../libphysx/src/Android/foundation/include $(LOCAL_PATH)/../../libphysx/include/Android
endif
LOCAL_SHARED_LIBRARIES := libzip msAGraphics msAUtil
include $(BUILD_SHARED_LIBRARY)
 