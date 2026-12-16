// ARM64 bridge for the exported ReXGlue settings of LibertyDroid v1.0.0.
extern void *dlopen(const char*, int);
extern void *dlsym(void*, const char*);
typedef int* (*IntRef)(void);
typedef unsigned* (*UIntRef)(void);
typedef _Bool* (*BoolRef)(void);
__attribute__((visibility("default")))
int Java_com_gta4port_MainActivity_applyDisplay(void *env, void *cls, unsigned char iv, unsigned char vga, int cap) {
    if (cap!=30 && cap!=40 && cap!=45 && cap!=60) return 1;
    void *lib=dlopen(iv?"libgta4iv.so":"libgta4.so", 2); // RTLD_NOW, reuse the game already loaded by the Activity.
    if (!lib) return 2;
    IntRef w=(IntRef)dlsym(lib,"_Z31FLAGS_video_mode_width_storage_v");
    IntRef h=(IntRef)dlsym(lib,"_Z32FLAGS_video_mode_height_storage_v");
    UIntRef rate=(UIntRef)dlsym(lib,"_Z31FLAGS_gta4_frame_limit_storage_v");
    BoolRef lock=(BoolRef)dlsym(lib,"_Z40FLAGS_vulkan_pacer_refresh_lock_storage_v");
    if (!w || !h || !rate || !lock) return 3;
    if(vga){*w()=640; *h()=480;}
    *rate()=cap;
    if(cap==45 || cap==40) *lock()=0;
    return (*rate()==(unsigned)cap && (!vga || (*w()==640 && *h()==480))) ? 0 : 4;
}
