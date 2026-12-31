#include "AndroidPlatform.h"

namespace skyfire::infrastructure {

bool AndroidPlatform::s_lockHeld = false;

void AndroidPlatform::acquireMulticastLock() {
    // JNI bridge to Java:
    // WifiManager wifi = (WifiManager) context.getSystemService(Context.WIFI_SERVICE);
    // MulticastLock lock = wifi.createMulticastLock("SkyfireLanBeacon");
    // lock.acquire();
    // Also acquire WifiManager.WifiLock if needed for scan.
    // Implementation in Android Java/Kotlin side.
    s_lockHeld = true;
}

void AndroidPlatform::releaseMulticastLock() {
    // JNI bridge:
    // if (lock != null && lock.isHeld()) lock.release();
    s_lockHeld = false;
}

bool AndroidPlatform::hasNearbyWifiPermission() {
    // JNI: context.checkSelfPermission(Manifest.permission.NEARBY_WIFI_DEVICES)
    // == PackageManager.PERMISSION_GRANTED
    // Only relevant for Android 13+ (API 33+)
    return true; // stub
}

void AndroidPlatform::requestNearbyWifiPermission() {
    // JNI: ActivityCompat.requestPermissions(activity,
    //   new String[]{Manifest.permission.NEARBY_WIFI_DEVICES}, REQUEST_CODE);
    // Handle callback in Java.
}

bool AndroidPlatform::isAppForeground() {
    // JNI: ActivityLifecycleCallbacks or ProcessLifecycleOwner
    return true; // stub
}

} // namespace skyfire::infrastructure
