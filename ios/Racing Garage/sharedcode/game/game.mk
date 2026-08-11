


include $(CLEAR_VARS)
LOCAL_MODULE    := StreetRacing3D
LOCAL_CFLAGS    := -Werror
LOCAL_SRC_FILES := interface.cpp UltimateRaceApp.cpp gui.cpp carPooler.cpp actor/userCar.cpp actor/multiPlayerCar.cpp actor/car.cpp actor/raceCar.cpp actor/trafficCar.cpp actor/carGraphics.cpp actor/carFactory.cpp guiStrings.cpp terrain.cpp actor/aiCar.cpp profile.cpp carColors.cpp gameModeManager.cpp gameLevel.cpp careerFactory.cpp scoreCalculater.cpp
LOCAL_SRC_FILES += menu/dayBonusMenu.cpp menu/baseMenu.cpp menu/mainMenu.cpp menu/purchaseMenu.cpp menu/garageMenu.cpp menu/gameMenu.cpp menu/profileMenu.cpp menu/playMenu.cpp menu/snapShotMenu.cpp menu/upgradeMenu.cpp menu/gameEndMenu.cpp menu/careerMenu.cpp menu/onlineMenu.cpp menu/achivementCompletedMenu.cpp menu/onlineErrorMenu.cpp menu/customRaceMenu.cpp 
LOCAL_LDLIBS    := -llog -lGLESv2
LOCAL_SHARED_LIBRARIES := libzip msAPhysics msAGui msAGraphics msAUtil msAEngine msASound
include $(BUILD_SHARED_LIBRARY)         