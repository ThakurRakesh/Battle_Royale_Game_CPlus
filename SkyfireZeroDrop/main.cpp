#include "Presentation/App.h"

int main() {
    skyfire::presentation::App app;
    if (!app.init()) return 1;
    int code = app.run();
    app.shutdown();
    return code;
}
