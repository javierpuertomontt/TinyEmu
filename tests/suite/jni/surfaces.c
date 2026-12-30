// Pictures and shared memory from native code: AHardwareBuffer, ASharedMemory, AImageDecoder, AndroidBitmap_compress, images of EGL.
typedef unsigned char u8;
typedef unsigned u32;
typedef unsigned long u64;
typedef struct { u32 w, h, layers, format; u64 usage; u32 stride, a; u64 b; } desc;
typedef struct { u32 w, h, stride, format, flags; } info;
void *dlopen(const char *, int), *dlsym(void *, const char *), *mmap(void *, u64, int, int, int, long);
int munmap(void *, u64), close(int), memcmp(const void *, const void *, u64), *__errno(void);
void *memcpy(void *, const void *, u64);
#define JNI(n) ((void *)((void **)*env)[n])
#define F(ret, lib, name, ...) ret (*name)(__VA_ARGS__) = dlsym(lib, #name); if (!name) return 1000 + __LINE__
#define OK(x) do { if (!(x)) return __LINE__; } while (0)
static u8 out[4096]; static u64 outs; static int calls;
static int take(void *me, const void *p, u64 n) { calls++; if (outs + n > sizeof out) return 0; memcpy(out + outs, p, n); outs += n; return (long)me == 77; }
/** 0, or the line that is wrong. `hard` is 4x2 with red at (1, 0); `pal` is shared memory that begins with 1, 2, 3; `png` is 3x2: red, green, blue over half transparent white. */
int Java_id_tinydroid_suite_Surfaces_nativeImage(void **env, void *cls, void *hard, void *pal, void *png, void **back) {
    void *a = dlopen("libandroid.so", 2), *j = dlopen("libjnigraphics.so", 2);
    F(void *, a, AHardwareBuffer_fromHardwareBuffer, void *, void *);
    F(int, a, AHardwareBuffer_allocate, const desc *, void **);
    F(void, a, AHardwareBuffer_acquire, void *);
    F(void, a, AHardwareBuffer_release, void *);
    F(void, a, AHardwareBuffer_describe, const void *, desc *);
    F(int, a, AHardwareBuffer_lock, void *, u64, int, const void *, void **);
    F(int, a, AHardwareBuffer_lockAndGetInfo, void *, u64, int, const void *, void **, int *, int *);
    F(int, a, AHardwareBuffer_unlock, void *, int *);
    F(int, a, AHardwareBuffer_isSupported, const desc *);
    void *h = AHardwareBuffer_fromHardwareBuffer(env, hard); OK(h);
    desc d = { 0 }; AHardwareBuffer_describe(h, &d); OK(d.w == 4 && d.h == 2 && d.layers == 1 && d.format == 1 && d.stride >= 4);
    u32 *p = 0; int bpp = 0, row = 0, fence = 5; AHardwareBuffer_acquire(h);
    OK(AHardwareBuffer_lock(h, 3, -1, 0, (void **)&p) == 0 && p[1] == 0xff0000ff); p[1] = 0xff00ff00; OK(AHardwareBuffer_unlock(h, &fence) == 0 && fence == -1); AHardwareBuffer_release(h);
    desc n = { 16, 8, 1, 1, 0x333 }; OK(AHardwareBuffer_isSupported(&n)); desc bad = { 16, 8, 1, 0x7777, 3 }; OK(!AHardwareBuffer_isSupported(&bad)); void *m = 0; OK(AHardwareBuffer_allocate(&bad, &m) != 0);
    OK(AHardwareBuffer_allocate(&n, &m) == 0 && m); OK(AHardwareBuffer_lockAndGetInfo(m, 0x33, -1, 0, (void **)&p, &bpp, &row) == 0 && bpp == 4 && row >= 64);
    for (int y = 0; y < 8; y++) for (int x = 0; x < 16; x++) p[y * row / 4 + x] = 0xff000000 | x * 16 | y * 32 << 8; AHardwareBuffer_unlock(m, 0);

    // shared memory: from Java, and of our own
    F(int, a, ASharedMemory_dupFromJava, void *, void *);
    F(int, a, ASharedMemory_create, const char *, u64);
    F(u64, a, ASharedMemory_getSize, int);
    F(int, a, ASharedMemory_setProt, int, int);
    int fd = ASharedMemory_dupFromJava(env, pal); OK(fd > 2); OK(ASharedMemory_getSize(fd) == 5000); u8 *q = mmap(0, 5000, 3, 1, fd, 0); OK((long)q > 0 && q[0] == 1 && q[2] == 3); q[4999] = 42; munmap(q, 5000); close(fd);
    fd = ASharedMemory_create("attempt", 9000); OK(fd > 2 && ASharedMemory_getSize(fd) == 9000); q = mmap(0, 9000, 3, 1, fd, 0); OK((long)q > 0 && q[8999] == 0); q[0] = 9;
    OK(ASharedMemory_setProt(fd, 1) == 0 && ASharedMemory_setProt(fd, 3) != 0); OK(mmap(0, 9000, 3, 1, fd, 0) == (void *)-1); u8 *r = mmap(0, 9000, 1, 1, fd, 0); OK((long)r > 0 && r[0] == 9); q[1] = 8; OK(r[1] == 8); munmap(q, 9000); munmap(r, 9000); close(fd); OK(ASharedMemory_getSize(999) == 0);

    // a picture is read and written
    F(int, j, AImageDecoder_createFromBuffer, const void *, u64, void **);
    F(const void *, j, AImageDecoder_getHeaderInfo, void *);
    F(int, j, AImageDecoderHeaderInfo_getWidth, const void *);
    F(const char *, j, AImageDecoderHeaderInfo_getMimeType, const void *);
    F(int, j, AImageDecoder_setTargetSize, void *, int, int);
    F(u64, j, AImageDecoder_getMinimumStride, void *);
    F(int, j, AImageDecoder_decodeImage, void *, void *, u64, u64);
    F(int, j, AImageDecoder_setUnpremultipliedRequired, void *, int);
    F(void, j, AImageDecoder_delete, void *);
    F(int, j, AndroidBitmap_compress, const info *, int, const void *, int, int, void *, int (*)(void *, const void *, u64));
    int len = ((int (*)(void *, void *))JNI(171))(env, png); void *bytes = ((void *(*)(void *, void *, void *))JNI(184))(env, png, 0); void *k = 0; u32 px[24];
    OK(AImageDecoder_createFromBuffer("keine", 5, &k) == -9); OK(AImageDecoder_createFromBuffer(bytes, len, &k) == 0 && k); const void *i = AImageDecoder_getHeaderInfo(k); OK(AImageDecoderHeaderInfo_getWidth(i) == 3 && !memcmp(AImageDecoderHeaderInfo_getMimeType(i), "image/png", 10));
    OK(AImageDecoder_getMinimumStride(k) == 12 && AImageDecoder_decodeImage(k, px, 8, 96) == -5 && AImageDecoder_decodeImage(k, px, 16, 32) == 0); OK(px[0] == 0xff0000ff && px[1] == 0xff00ff00 && px[2] == 0xffff0000 && px[4] == 0x80808080);
    AImageDecoder_setUnpremultipliedRequired(k, 1); OK(AImageDecoder_decodeImage(k, px, 12, 24) == 0 && px[3] == 0x80ffffff); OK(AImageDecoder_setTargetSize(k, 6, 4) == 0 && AImageDecoder_getMinimumStride(k) == 24 && AImageDecoder_decodeImage(k, px, 24, 96) == 0 && px[0] == 0xff0000ff); AImageDecoder_delete(k);
    info f = { 3, 2, 12, 1, 0 }; u32 src[6] = { 0xff0000ff, 0xff00ff00, 0xffff0000, 0x80808080, 0, 0xffffffff }; OK(AndroidBitmap_compress(&f, 0, src, 1, 100, (void *)77, take) == 0 && calls > 0 && outs > 40); OK(AndroidBitmap_compress(&f, 0, src, 9, 100, (void *)77, take) == -1);
    OK(AImageDecoder_createFromBuffer(out, outs, &k) == 0 && AImageDecoder_decodeImage(k, px, 12, 24) == 0 && !memcmp(px, src, 24)); AImageDecoder_delete(k); outs = 0; OK(AndroidBitmap_compress(&f, 0, src, 1, 100, (void *)78, take) < 0);
    ((void (*)(void *, void *, void *, int))JNI(192))(env, png, bytes, 2);

    // the picture in a texture, by way of an image of EGL; there is a context
    void *e = dlopen("libEGL.so", 2), *g = dlopen("libGLESv2.so", 2);
    F(void *, e, eglGetProcAddress, const char *);
    F(void *, e, eglGetCurrentDisplay);
    F(void, g, glGenTextures, int, u32 *); F(void, g, glBindTexture, u32, u32); F(void, g, glGenFramebuffers, int, u32 *); F(void, g, glBindFramebuffer, u32, u32); F(void, g, glFramebufferTexture2D, u32, u32, u32, u32, int); F(void, g, glReadPixels, int, int, int, int, u32, u32, void *); F(u32, g, glGetError); F(u32, g, glCheckFramebufferStatus, u32);
    void *(*client)(const void *) = eglGetProcAddress("eglGetNativeClientBufferANDROID"), *(*make)(void *, void *, u32, void *, const int *) = eglGetProcAddress("eglCreateImageKHR"); void (*target)(u32, void *) = eglGetProcAddress("glEGLImageTargetTexture2DOES"); int (*gone)(void *, void *) = eglGetProcAddress("eglDestroyImageKHR"); OK(client && make && target && gone);
    void *image = make(eglGetCurrentDisplay(), 0, 0x3140, client(m), 0); OK(image); OK(!make(eglGetCurrentDisplay(), 0, 0x3140, 0, 0));
    u32 t = 0, fb = 0, c = 0; glGenTextures(1, &t); glBindTexture(0x0de1, t); target(0x0de1, image); OK(glGetError() == 0); glGenFramebuffers(1, &fb); glBindFramebuffer(0x8d40, fb); glFramebufferTexture2D(0x8d40, 0x8ce0, 0x0de1, t, 0); OK(glCheckFramebufferStatus(0x8d40) == 0x8cd5);
    glReadPixels(5, 6, 1, 1, 0x1908, 0x1401, &c); OK(c == (0xff000000 | 5 * 16 | 6 * 32 << 8)); glBindFramebuffer(0x8d40, 0); OK(gone(eglGetCurrentDisplay(), image)); OK(glGetError() == 0);

    // what is made here goes to Java
    F(void *, a, AHardwareBuffer_toHardwareBuffer, void *, void *);
    void *o = AHardwareBuffer_toHardwareBuffer(env, m); OK(o); ((void (*)(void *, void *, int, void *))JNI(174))(env, back, 0, o); AHardwareBuffer_release(m);
    // a graphics card that is not there is not found either
    void *v = dlopen("libvulkan.so", 2); if (v) { F(int, v, vkCreateInstance, const void *, const void *, void **); void *in = 0; OK(vkCreateInstance(0, 0, &in) < 0);
        // engines ask for all functions by name, as Flutter does: without an instance only for those that make one
        F(void *, v, vkGetInstanceProcAddr, void *, const char *); int (*make)(const void *, const void *, void **) = vkGetInstanceProcAddr(0, "vkCreateInstance"), (*list)(const char *, u32 *, void *) = vkGetInstanceProcAddr(0, "vkEnumerateInstanceExtensionProperties"), (*version)(u32 *) = vkGetInstanceProcAddr(0, "vkEnumerateInstanceVersion");
        u32 n = 7; OK(make && make(0, 0, &in) < 0); OK(list && list(0, &n, 0) == 0 && n == 0); OK(version && version(&n) == 0 && n >> 22 == 1); OK(!vkGetInstanceProcAddr(0, "vkCreateDevice")); }
    return 0;
}

/** A decoder of an app's own: `n` pictures of w x h into a window, each brighter by 20 than the one before, in the format YV12, NV21 or P010; U is 90, V is 200, and the first line darker. 0, or the line that is wrong. */
int Java_id_tinydroid_suite_Surfaces_video(void **env, void *cls, void *surface, int w, int h, int n, int format) {
    void *a = dlopen("libandroid.so", 2), *l = dlopen("libnativewindow.so", 2);
    typedef struct { int w, h, stride, format; void *bits; u32 r[6]; } buf;
    F(void *, a, ANativeWindow_fromSurface, void *, void *);
    F(int, a, ANativeWindow_setBuffersGeometry, void *, int, int, int);
    F(int, a, ANativeWindow_getFormat, void *);
    F(int, l, ANativeWindow_setBuffersDataSpace, void *, int);
    F(int, a, ANativeWindow_lock, void *, buf *, void *);
    F(int, a, ANativeWindow_unlockAndPost, void *);
    F(void, a, ANativeWindow_release, void *);
    void *z = ANativeWindow_fromSurface(env, surface); OK(z); OK(ANativeWindow_setBuffersGeometry(z, w, h, format) == 0 && ANativeWindow_getFormat(z) == format);
    if (format == 0x2b || format == 2) { // red 255, green 128, blue 64: as ten bits each, or without a word about the alpha
        buf b = { 0 }; OK(ANativeWindow_lock(z, &b, 0) == 0 && b.format == format); for (int i = 0; i < b.stride * h; i++) ((u32 *)b.bits)[i] = format == 2 ? 255 | 128 << 8 | 64 << 16 : 1023 | 514 << 10 | 257 << 20 | 3u << 30;
        OK(ANativeWindow_unlockAndPost(z) == 0); ANativeWindow_release(z); return 0;
    }
    OK(ANativeWindow_setBuffersGeometry(z, w, h, 0x7777) != 0 && ANativeWindow_getFormat(z) == format);
    // all 256 steps, BT.601
    OK(ANativeWindow_setBuffersDataSpace(z, 1 << 27 | 3 << 22 | 2 << 16) == 0);
    for (int k = 0; k < n; k++) {
        buf b = { 0 }; OK(ANativeWindow_lock(z, &b, 0) == 0); OK(b.w == w && b.h == h && b.format == format && b.stride >= w && b.stride % 16 == 0);
        u8 *p = b.bits; int c = (b.stride / 2 + 15) & ~15, hh = (h + 1) / 2;
        if (format == 0x36) { // ten bits in the upper part of sixteen, U first
            unsigned short *q = b.bits; for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) q[y * b.stride + x] = 60 + 20 * k - (y == 0) * 40 << 8 | 0x40;
            q += b.stride * h; for (int y = 0; y < hh; y++) for (int x = 0; x < (w + 1) / 2; x++) { q[y * b.stride + 2 * x] = 90 << 8 | 0x80; q[y * b.stride + 2 * x + 1] = 200 << 8; }
            OK(ANativeWindow_unlockAndPost(z) == 0); continue;
        }
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) p[y * b.stride + x] = 60 + 20 * k - (y == 0) * 40;
        p += b.stride * h;
        if (format == 0x11) { for (int y = 0; y < hh; y++) for (int x = 0; x < (w + 1) / 2; x++) { p[y * b.stride + 2 * x] = 200; p[y * b.stride + 2 * x + 1] = 90; } }
        else for (int y = 0; y < hh; y++) for (int x = 0; x < (w + 1) / 2; x++) { p[y * c + x] = 200; p[(hh + y) * c + x] = 90; }
        OK(ANativeWindow_unlockAndPost(z) == 0);
    }
    ANativeWindow_release(z); return 0;
}
/** What a bitmap answers that is asked for its buffer: only those of Config.HARDWARE have one. */
int Java_id_tinydroid_suite_Surfaces_box(void **env, void *cls, void *bitmap) {
    void *a = dlopen("libandroid.so", 2), *j = dlopen("libjnigraphics.so", 2), *h = 0;
    F(void, a, AHardwareBuffer_release, void *); F(int, j, AndroidBitmap_getHardwareBuffer, void *, void *, void **);
    int r = AndroidBitmap_getHardwareBuffer(env, bitmap, &h); if (r == 0) { OK(h); AHardwareBuffer_release(h); } return r;
}
/** Walks along a path as androidx.graphics.path does in Android 11: in the memory of Skia. 0, or the line that is wrong. */
int Java_id_tinydroid_suite_Surfaces_points(void **env, void *cls, void *path) {
    void *k = ((void *(*)(void *, void *))JNI(31))(env, path), *f = ((void *(*)(void *, void *, const char *, const char *))JNI(94))(env, k, "mNativePath", "J"); OK(f);
    char *ref = *((char **(*)(void *, void *, void *))JNI(101))(env, path, f); OK(ref);
    float *p = *(float **)(ref + 0x18); u8 *v = *(u8 **)(ref + 0x28); static const u8 want[] = { 0, 1, 2, 4, 5 };
    OK(*(int *)(ref + 0x24) == 7); OK(*(int *)(ref + 0x34) == 5); OK(memcmp(v, want, 5) == 0);
    for (int i = 0; i < 14; i++) OK(p[i] == i + 1);
    return 0;
}
