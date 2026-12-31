#pragma once
#ifndef SKYFIRE_JNI_BRIDGE_H
#define SKYFIRE_JNI_BRIDGE_H

#include <jni.h>
#include <android/native_activity.h>
#include <android/log.h>

#define LOG_TAG "SkyfireJNI"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

#ifdef __cplusplus
extern "C" {
#endif

// Called from Java onCreate
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnCreate(JNIEnv* env, jobject thiz,
                                                      jobject assetManager,
                                                      jstring internalDataPath);

// Called from Java onResume
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnResume(JNIEnv* env, jobject thiz);

// Called from Java onPause
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnPause(JNIEnv* env, jobject thiz);

// Called from Java onDestroy
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnDestroy(JNIEnv* env, jobject thiz);

// Called from Java onWindowFocusChanged
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnWindowFocusChanged(JNIEnv* env, jobject thiz,
                                                                  jboolean hasFocus);

// Called from Java onInputEvent (for touch/key handling)
JNIEXPORT jboolean JNICALL
Java_com_skyfire_zerodrop_MainActivity_nativeOnInputEvent(JNIEnv* env, jobject thiz,
                                                          jobject event);

// Called from Java to acquire multicast lock
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_acquireMulticastLock(JNIEnv* env, jobject thiz);

// Called from Java to release multicast lock
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_releaseMulticastLock(JNIEnv* env, jobject thiz);

// Called from Java to check nearby wifi permission
JNIEXPORT jboolean JNICALL
Java_com_skyfire_zerodrop_MainActivity_hasNearbyWifiPermission(JNIEnv* env, jobject thiz);

// Called from Java to request nearby wifi permission
JNIEXPORT void JNICALL
Java_com_skyfire_zerodrop_MainActivity_requestNearbyWifiPermission(JNIEnv* env, jobject thiz);

#ifdef __cplusplus
}
#endif

#endif // SKYFIRE_JNI_BRIDGE_H
