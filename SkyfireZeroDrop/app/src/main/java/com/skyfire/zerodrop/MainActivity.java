package com.skyfire.zerodrop;

import android.Manifest;
import android.app.Activity;
import android.content.Context;
import android.content.pm.PackageManager;
import android.net.wifi.WifiManager;
import android.os.Build;
import android.os.Bundle;
import android.util.Log;

import androidx.annotation.NonNull;
import androidx.core.app.ActivityCompat;
import androidx.core.content.ContextCompat;

public class MainActivity extends Activity {
    private static final String TAG = "SkyfireMainActivity";
    private static final int REQUEST_NEARBY_WIFI = 1001;

    private WifiManager.MulticastLock multicastLock;
    private WifiManager wifiManager;

    static {
        System.loadLibrary("skyfire_jni");
    }

    // Native methods
    public native void nativeOnCreate(android.content.res.AssetManager assetManager, String internalDataPath);
    public native void nativeOnResume();
    public native void nativeOnPause();
    public native void nativeOnDestroy();
    public native void nativeOnWindowFocusChanged(boolean hasFocus);
    public native boolean nativeOnInputEvent(android.view.InputEvent event);

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        setContentView(R.layout.activity_main);

        // Fullscreen immersive mode
        hideSystemUI();

        // Initialize WifiManager for multicast lock
        wifiManager = (WifiManager) getApplicationContext().getSystemService(Context.WIFI_SERVICE);
        if (wifiManager != null) {
            multicastLock = wifiManager.createMulticastLock("SkyfireLanBeacon");
            multicastLock.setReferenceCounted(true);
        }

        // Request NEARBY_WIFI_DEVICES on Android 13+
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            if (ContextCompat.checkSelfPermission(this, Manifest.permission.NEARBY_WIFI_DEVICES)
                    != PackageManager.PERMISSION_GRANTED) {
                ActivityCompat.requestPermissions(this,
                        new String[]{Manifest.permission.NEARBY_WIFI_DEVICES},
                        REQUEST_NEARBY_WIFI);
            }
        }

        // Call native onCreate
        String dataPath = getFilesDir().getAbsolutePath();
        nativeOnCreate(getAssets(), dataPath);
    }

    @Override
    protected void onResume() {
        super.onResume();
        hideSystemUI();
        nativeOnResume();
    }

    @Override
    protected void onPause() {
        super.onPause();
        nativeOnPause();
    }

    @Override
    protected void onDestroy() {
        super.onDestroy();
        releaseMulticastLock();
        nativeOnDestroy();
    }

    @Override
    public void onWindowFocusChanged(boolean hasFocus) {
        super.onWindowFocusChanged(hasFocus);
        if (hasFocus) {
            hideSystemUI();
        }
        nativeOnWindowFocusChanged(hasFocus);
    }

    @Override
    public boolean onTouchEvent(android.view.MotionEvent event) {
        return nativeOnInputEvent(event);
    }

    @Override
    public boolean onGenericMotionEvent(android.view.MotionEvent event) {
        return nativeOnInputEvent(event);
    }

    @Override
    public boolean onKeyDown(int keyCode, android.view.KeyEvent event) {
        return nativeOnInputEvent(event);
    }

    @Override
    public boolean onKeyUp(int keyCode, android.view.KeyEvent event) {
        return nativeOnInputEvent(event);
    }

    @Override
    public void onRequestPermissionsResult(int requestCode, @NonNull String[] permissions,
                                           @NonNull int[] grantResults) {
        super.onRequestPermissionsResult(requestCode, permissions, grantResults);
        if (requestCode == REQUEST_NEARBY_WIFI) {
            if (grantResults.length > 0 && grantResults[0] == PackageManager.PERMISSION_GRANTED) {
                Log.i(TAG, "NEARBY_WIFI_DEVICES permission granted");
            } else {
                Log.w(TAG, "NEARBY_WIFI_DEVICES permission denied");
            }
        }
    }

    // Called from JNI
    public void acquireMulticastLock() {
        if (multicastLock != null && !multicastLock.isHeld()) {
            multicastLock.acquire();
            Log.i(TAG, "MulticastLock acquired");
        }
    }

    // Called from JNI
    public void releaseMulticastLock() {
        if (multicastLock != null && multicastLock.isHeld()) {
            multicastLock.release();
            Log.i(TAG, "MulticastLock released");
        }
    }

    // Called from JNI
    public boolean hasNearbyWifiPermission() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            return ContextCompat.checkSelfPermission(this, Manifest.permission.NEARBY_WIFI_DEVICES)
                    == PackageManager.PERMISSION_GRANTED;
        }
        return true; // Pre-Android 13 doesn't need this permission
    }

    // Called from JNI
    public void requestNearbyWifiPermission() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.TIRAMISU) {
            ActivityCompat.requestPermissions(this,
                    new String[]{Manifest.permission.NEARBY_WIFI_DEVICES},
                    REQUEST_NEARBY_WIFI);
        }
    }

    private void hideSystemUI() {
        getWindow().getDecorView().setSystemUiVisibility(
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY
                        | View.SYSTEM_UI_FLAG_LAYOUT_STABLE
                        | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
                        | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
                        | View.SYSTEM_UI_FLAG_FULLSCREEN);
    }
}
