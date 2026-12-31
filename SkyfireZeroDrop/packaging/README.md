# Skyfire: Zerodrop — Ship-Ready Packaging Guide

## Windows (Steam / Microsoft Store / Direct)

### Build
```bash
# In VS 2026 Developer Command Prompt
cmake --preset vs-x64-release
cmake --build --preset build-release
```

### Output
- `build/x64-Release/skyfire.exe` — main executable
- `build/x64-Release/*.dll` — raylib, OpenSSL (if dynamic)

### Steam Build
1. Install Steamworks SDK
2. Enable `SKYFIRE_STEAM=ON` in CMake
3. Configure `steam_appid.txt` with your AppID
4. Run `steamcmd` to upload:
```bash
steamcmd +login <user> +run_app_build_http ..\steam_build.vdf +quit
```

### Microsoft Store (MSIX)
1. `makeappx` packaging
2. Sign with certificate
3. Submit via Partner Center

### Direct Distribution
- Zip `skyfire.exe` + `assets/` folder
- Include `README.txt` with controls
- Code-sign with EV certificate (recommended)

---

## Android (Google Play)

### Prerequisites
- Android NDK r26+
- Android SDK 34
- Keystore (keep secure! Backup offline + cloud)

### Build
```bash
# From project root
mkdir -p build_android
cd build_android
cmake -DCMAKE_TOOLCHAIN_FILE=../android.toolchain.cmake \
      -DANDROID_NDK=/path/to/ndk \
      -DANDROID_ABI=arm64-v8a \
      -DANDROID_PLATFORM=android-33 \
      ..
cmake --build . --config Release --parallel

# Gradle assemble
cd ../app
./gradlew assembleRelease
```

### Output
- `app/build/outputs/apk/release/app-release.apk` (or `.aab` for bundle)

### Google Play Upload
1. Generate signed AAB: `./gradlew bundleRelease`
2. Upload to Play Console
3. Fill IARC questionnaire
4. Add Privacy Policy URL
5. Add screenshots (4-8), feature graphic, trailer (optional)
6. Target: Android 13+ (API 33), ARM64 only
7. Test on physical devices: Pixel 7/8, Samsung S23/24, mid-range

---

## Required Assets (Pre-Launch Checklist)

### App Icons
- `Assets/icon_512.png` — 512×512 (store)
- `app/src/main/res/mipmap-xxxhdpi/ic_launcher.png` — 192×192
- `app/src/main/res/mipmap-xxhdpi/ic_launcher.png` — 144×144
- `app/src/main/res/mipmap-xhdpi/ic_launcher.png` — 96×96
- `app/src/main/res/mipmap-hdpi/ic_launcher.png` — 72×72
- `app/src/main/res/mipmap-mdpi/ic_launcher.png` — 48×48
- Adaptive icon: `ic_launcher_foreground.png` + `ic_launcher_background.xml`

### Splash Screen
- `Assets/splash.png` — 2048×2048 (portrait/landscape)
- Android: `app/src/main/res/drawable/splash.xml` with layered drawable

### Store Assets
- Screenshots: 4-8 (16:9, 1080p min)
- Feature graphic: 1024×500
- Trailer: 30-60s MP4 (optional but recommended for Steam)
- Privacy Policy: hosted URL (required)

### Legal
- `RELEASE_NOTES.md` — version, changelog, known issues
- `PRIVACY_POLICY.md` — hosted URL
- `ATTRIBUTION.md` — BouncyCastle MIT, OpenSSL, raylib licenses
- IARC certificate (downloaded from IARC)
- Trademark clearance (USPTO, EUIPO, Indian TM, WIPO, app store search)

### Keystore (CRITICAL)
- **Backup locally (encrypted) + cloud (encrypted)**
- Losing it = permanent inability to update on Play Store
- Store: `keystore/skyfire-release.jks`
- Alias: `skyfire`
- Validity: 25+ years

---

## Testing Checklist (M5 Gate)

Run `skyfire_prelaunch_check` — must pass all 17 required checks.

Run `skyfire_acceptance` — all 106 tests must pass.

### Physical Device Tests
| Device | Test |
|---|---|
| Pixel 8 (Android 14) | LAN beacon discovery, 2s join |
| Samsung S24 (Android 14) | MulticastLock acquire/release |
| Mid-range (Android 13) | Performance tier Medium |
| Low-end (Android 12) | Performance tier Low |
| Windows 11 x64 | Full offline match, LAN host/client |
| Steam Deck | Controller support, 800p |

---

## CI/CD Pipeline (GitHub Actions Example)

```yaml
# .github/workflows/build.yml
name: Build & Test
on: [push, pull_request]
jobs:
  windows:
    runs-on: windows-latest
    steps:
      - uses: actions/checkout@v4
      - name: Setup MSVC
        uses: ilammy/msvc-dev-cmd@v1
      - name: Configure CMake
        run: cmake --preset vs-x64-release
      - name: Build
        run: cmake --build --preset build-release
      - name: Run Tests
        run: ctest --output-on-failure -C Release
      - name: Acceptance Tests
        run: ./build/x64-Release/skyfire_acceptance.exe
      - name: Pre-launch Check
        run: ./build/x64-Release/skyfire_prelaunch_check.exe

  android:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4
      - name: Setup NDK
        uses: nttld/setup-ndk@v1
        with: { ndk-version: r26c }
      - name: Configure CMake
        run: cmake -DCMAKE_TOOLCHAIN_FILE=$ANDROID_NDK/build/cmake/android.toolchain.cmake -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-33 -B build_android
      - name: Build
        run: cmake --build build_android --config Release --parallel
      - name: Gradle Assemble
        run: cd app && ./gradlew assembleRelease
```

---

## Versioning & Release Process

```
v1.0.0  ->  Initial release
v1.0.1  ->  Hotfix
v1.1.0  ->  Content update (maps, cosmetics)
v2.0.0  ->  Server-backed v2 (friends, guilds, chat, global matchmaking)
```

### Release Steps
1. Update `RELEASE_NOTES.md`
2. Tag: `git tag -a v1.0.0 -m "Release v1.0.0"`
3. Push tags: `git push origin --tags`
4. CI builds + artifacts
5. Windows: Upload to Steam/Store
6. Android: Upload AAB to Play Console
7. Verify on test tracks
8. Promote to production
9. Monitor crash-free rate (target ≥99.5%)
10. Post-launch: KPI tracking (D1/D7/D30 retention, session length, conversion)

---

## Support & Operations

- Support email: `support@skyfire.example.com` (configure in Settings → Support)
- Crash logs: local `logs/` + user export
- Analytics: local CSV only (telemetry)
- Server v2: separate repository (`skyfire-server`)

---

## Emergency Rollback

If critical bug in production:
1. Steam: Revert to previous build in Steamworks
2. Play Console: Halt rollout, promote previous version
3. Hotfix: `v1.0.x` patch within 24h

---

*End of packaging guide.*