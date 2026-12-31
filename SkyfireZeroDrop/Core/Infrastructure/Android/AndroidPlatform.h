#pragma once
#ifndef SKYFIRE_INFRA_ANDROID_PLATFORM_H
#define SKYFIRE_INFRA_ANDROID_PLATFORM_H

#include <cstdint>

namespace skyfire::infrastructure {

/// Android-specific platform hooks (JNI bridge).
/// Called from Presentation when LAN browser opens/closes.
/// Only compiled when targeting Android (CMAKE_SYSTEM_NAME=Android).
class AndroidPlatform {
public:
    /// Acquire WifiManager.MulticastLock for LAN beacon reception.
    /// Must be called when LAN Party browser opens.
    static void acquireMulticastLock();

    /// Release the multicast lock when browser closes or app backgrounds.
    static void releaseMulticastLock();

    /// Check if NEARBY_WIFI_DEVICES permission is granted (Android 13+).
    static bool hasNearbyWifiPermission();

    /// Request NEARBY_WIFI_DEVICES if targetSdk >= 33.
    static void requestNearbyWifiPermission();

    /// Check if app is in foreground.
    static bool isAppForeground();

private:
    static bool s_lockHeld;
};

} // namespace skyfire::infrastructure
#endif
