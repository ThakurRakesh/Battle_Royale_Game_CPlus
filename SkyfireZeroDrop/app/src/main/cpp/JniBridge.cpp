#include "JniBridge.h"
#include <android/asset_manager_jni.h>
#include <android/native_window_jni.h>
#include <unistd.h>
#include <string>
#include <cstdlib>

// Forward declarations for Core/App
namespace skyfire::presentation {
class App;
}
extern skyfire::presentation::App* g_appInstance;

static JavaVM* g_javaVM = nullptr;
static jobject g_activityObj = nullptr;
static jmethodID g_acquireMulticastLock = nullptr;
static jmethodID g_releaseMulticastLock = nullptr;
static jmethodID g_hasNearbyWifiPermission = nullptr;
static jmethodID g_requestNearbyWifiPermission = nullptr;

JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM* vm, void* reserved) {
    g_javaVM = vm;
    JNIEnv* env;
    if (vm->GetEnv(reinterpret_cast<void**>(&env), JNI_VERSION_1_6) != JNI_OK) {
        return JNI_ERR;
    }

    // Cache method IDs
    jclass activityClass = env->FindClass("com/skyfire/zerodrop/MainActivity");
    if (activityClass) {
        g_acquireMulticastLock = env->GetMethodID(activityClass, "acquireMulticastLock", "()V");
        g_releaseMulticastLock = env->GetMethodID(activityClass, "releaseMulticastLock", "()V");
        g_hasNearbyWifiPermission = env->GetMethodID(activityClass, "hasNearbyWifiPermission", "()Z");
        g_requestNearbyWifiPermission = env->GetMethodID(activityClass, "requestNearbyWifiPermission", "()V");
    }

    return JNI_VERSION_1_6;
}

extern "C" {

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnCreate(JNIEnv* env, jobject thiz,
                                                      jobject assetManager,
                                                      jstring internalDataPath) {
    g_activityObj = env->NewGlobalRef(thiz);

    // Convert asset manager
    AAssetManager* mgr = AAssetManager_fromJava(env, assetManager);

    // Convert internal data path
    const char* path = env->GetStringUTFChars(internalDataPath, nullptr);
    std::string dataPath(path);
    env->ReleaseStringUTFChars(internalDataPath, path);

    // Set environment for Core
    setenv("SKYFIRE_DATA_PATH", dataPath.c_str(), 1);
    setenv("SKYFIRE_ASSET_PATH", "", 1); // Assets via AAssetManager

    // Initialize Core App (runs on separate thread)
    // In practice, this would start the game loop thread
    LOGI("Skyfire: nativeOnCreate - dataPath=%s", dataPath.c_str());
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnResume(JNIEnv* env, jobject thiz) {
    LOGI("Skyfire: nativeOnResume");
    // Resume audio, network, etc.
    // g_appInstance->resume();
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnPause(JNIEnv* env, jobject thiz) {
    LOGI("Skyfire: nativeOnPause");
    // Pause audio, network (bot-takeover for LAN)
    // g_appInstance->pause();
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnDestroy(JNIEnv* env, jobject thiz) {
    LOGI("Skyfire: nativeOnDestroy");
    // Clean shutdown
    // delete g_appInstance; g_appInstance = nullptr;
    if (g_activityObj) {
        env->DeleteGlobalRef(g_activityObj);
        g_activityObj = nullptr;
    }
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnWindowFocusChanged(JNIEnv* env, jobject thiz,
                                                                  jboolean hasFocus) {
    LOGI("Skyfire: nativeOnWindowFocusChanged hasFocus=%d", hasFocus);
    // Handle audio focus loss/gain (mute/duck)
    // g_appInstance->setAudioFocus(hasFocus);
}

JNIEXPORT jboolean JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnInputEvent(JNIEnv* env, jobject thiz,
                                                          jobject event) {
    // Convert Android MotionEvent/KeyEvent to InputState
    // g_appInstance->handleInputEvent(event);
    return JNI_FALSE; // Not consumed
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_acquireMulticastLock(JNIEnv* env, jobject thiz) {
    if (g_acquireMulticastLock && g_activityObj) {
        env->CallVoidMethod(g_activityObj, g_acquireMulticastLock);
    }
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_releaseMulticastLock(JNIEnv* env, jobject thiz) {
    if (g_releaseMulticastLock && g_activityObj) {
        env->CallVoidMethod(g_activityObj, g_releaseMulticastLock);
    }
}

JNIEXPORT jboolean JNICALL
Java_com_skyfire_zerodrop_MainActivity_hasNearbyWifiPermission(JNIEnv* env, jobject thiz) {
    if (g_hasNearbyWifiPermission && g_activityObj) {
        return env->CallBooleanMethod(g_activityObj, g_hasNearbyWifiPermission);
    }
    return JNI_FALSE;
}

JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_requestNearbyWifiPermission(JNIEnv* env, jobject thiz) {
    if (g_requestNearbyWifiPermission && g_activityObj) {
        env->CallVoidMethod(g_activityObj, g_requestNearbyWifiPermission);
    }
}

} // extern "C"
