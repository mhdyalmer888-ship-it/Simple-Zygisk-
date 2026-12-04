#include <android/log.h>
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
#include "zygisk.hpp"

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, "SRS_ZYGISK", __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, "SRS_ZYGISK", __VA_ARGS__)

class SimpleHook : public zygisk::ModuleBase {
public:
    void onLoad(zygisk::Api* api, JNIEnv* env) override {
        this->api = api;
        this->env = env;
    }

    void postAppSpecialize(const zygisk::AppSpecializeArgs* args) override {
        if (!args || !args->nice_name) return;
        if (strcmp(args->nice_name, "com.pubg.krmobile") != 0) return;

        FILE* f = fopen("/data/local/tmp/libpubgm_path.txt", "r");
        char path[512] = "/data/app/~~pFIvfo4s1i9-EZBI4o-tmA==/com.pubg.krmobile-vemrH-G3sUQovNang8BcSA==/lib/arm64/libpubgm.so";
        if (f) {
            if (fgets(path, sizeof(path), f)) {
                path[strcspn(path, "\r\n")] = 0;
            }
            fclose(f);
        }

        void* h = dlopen(path, RTLD_NOW);
        if (h) LOGI("LOADED OK: %s", path);
        else LOGE("LOAD FAIL (%s): %s", path, dlerror());
    }

private:
    zygisk::Api* api = nullptr;
    JNIEnv* env = nullptr;
};

REGISTER_ZYGISK_MODULE(SimpleHook)
