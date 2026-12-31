#include <android_native_app_glue.h>
#include <android/log.h>
#include <memory>
#include <thread>
#include <chrono>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "SkyfireAndroid", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "SkyfireAndroid", __VA_ARGS__)

// Forward declare Core App
namespace skyfire::presentation {
class App;
}

static std::unique_ptr<skyfire::presentation::App> g_app;
static std::thread g_gameThread;
static bool g_running = false;

// Game loop thread
static void gameLoop(android_app* app) {
    LOGI("Game thread started");

    // Initialize Core App
    g_app = std::make_unique<skyfire::presentation::App>();
    if (!g_app->init()) {
        LOGE("App init failed");
        return;
    }

    g_running = true;

    // Main loop
    while (g_running && !app->destroyRequested) {
        // Process Android events
        int events;
        android_poll_source* source;
        while (ALooper_pollAll(0, nullptr, &events, reinterpret_cast<void**>(&source)) >= 0) {
            if (source) source->process(app, source);
        }

        // Run one frame
        if (!g_app->run()) {
            break;
        }

        // Frame rate limiting (target 120 FPS = ~8.33ms)
        std::this_thread::sleep_for(std::chrono::milliseconds(8));
    }

    g_app->shutdown();
    g_app.reset();
    LOGI("Game thread exited");
}

void android_main(struct android_app* app) {
    LOGI("android_main entry");

    // Set up native activity callbacks
    app->onAppCmd = [](android_app* app, int32_t cmd) {
        switch (cmd) {
            case APP_CMD_INIT_WINDOW:
                LOGI("APP_CMD_INIT_WINDOW");
                break;
            case APP_CMD_TERM_WINDOW:
                LOGI("APP_CMD_TERM_WINDOW");
                break;
            case APP_CMD_DESTROY:
                LOGI("APP_CMD_DESTROY");
                g_running = false;
                if (g_gameThread.joinable()) g_gameThread.join();
                break;
            case APP_CMD_GAINED_FOCUS:
                LOGI("APP_CMD_GAINED_FOCUS");
                break;
            case APP_CMD_LOST_FOCUS:
                LOGI("APP_CMD_LOST_FOCUS");
                break;
            case APP_CMD_LOW_MEMORY:
                LOGI("APP_CMD_LOW_MEMORY");
                break;
        }
    };

    // Start game thread
    g_gameThread = std::thread(gameLoop, app);
    g_gameThread.detach(); // Let it run independently

    // Main thread processes events
    while (!app->destroyRequested) {
        int events;
        android_poll_source* source;
        if (ALooper_pollAll(16, nullptr, &events, reinterpret_cast<void**>(&source)) >= 0) {
            if (source) source->process(app, source);
        }
    }
}
