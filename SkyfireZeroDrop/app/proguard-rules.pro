# Skyfire: Zerodrop ProGuard rules

# Keep JNI bridge
-keep class com.skyfire.zerodrop.MainActivity {
    native <methods>;
    public <methods>;
}

# Keep billing client
-keep class com.android.billingclient.** { *; }

# Keep native methods
-keepclasseswithmembernames class * {
    native <methods>;
}

# Don't obfuscate JNI class names
-keepclassmembers class * {
    public static native <methods>;
}

# Android support
-keep class androidx.** { *; }
-keep interface androidx.** { *; }

# Billing
-dontwarn com.android.billingclient.**

# JNI
-keep class * implements android.os.Parcelable {
    public static final android.os.Parcelable$Creator *;
}
