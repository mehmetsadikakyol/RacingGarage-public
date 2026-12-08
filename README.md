# Racing Garage

A 3D car racing game for Android and iOS, built on my own C++ engine
([msAEngine](https://github.com/mehmetsadikakyol/msAEngine-public)) with PhysX vehicle physics.

## Repository layout

| Folder | Contents |
|---|---|
| `android/` | Android app (Java + JNI, ndk-build). The shared C++ game lives in `app/src/main/jni/game` and the engine in `app/src/main/jni/msA` |
| `ios/` | iOS app (Objective-C + C++ bridge) with the same shared game and engine code |

## Game code

- Car actors: player, AI, traffic and multiplayer cars, car factory and pooling
- Career and custom race modes, garage and upgrade menus, daily bonus, achievements
- Terrain, level loading and score calculation

## Notes

PhysX, libzip and ad SDK binaries, plus signing and license keys, are not included.
The game was first written in 2016; the history here covers its 2026 port to PhysX 3.4, 64-bit ABIs and the current Android SDK.
