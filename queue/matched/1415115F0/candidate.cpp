// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001415115F0
{
    virtual ~Deletable_00000001415115F0();
};

extern Deletable_00000001415115F0* Context_default_instance_;   // 0x0000000141E112F8
extern Deletable_00000001415115F0* g_0000000141E11340;   // 0x0000000141E11340
extern Deletable_00000001415115F0* Context_ProgramInfo_default_instance_;   // 0x0000000141E11300
extern Deletable_00000001415115F0* Context_ProgramInfo_SdkInfo_default_instance_;   // 0x0000000141E11310
extern Deletable_00000001415115F0* g_0000000141E11308;   // 0x0000000141E11308
extern Deletable_00000001415115F0* g_0000000141E11348;   // 0x0000000141E11348
extern Deletable_00000001415115F0* g_0000000141E11338;   // 0x0000000141E11338
extern Deletable_00000001415115F0* g_0000000141E11330;   // 0x0000000141E11330
extern Deletable_00000001415115F0* g_0000000141E11328;   // 0x0000000141E11328
extern Deletable_00000001415115F0* g_0000000141E11320;   // 0x0000000141E11320
extern Deletable_00000001415115F0* g_0000000141E11318;   // 0x0000000141E11318

// 0x00000001415115F0
void sub_00000001415115F0()
{
    delete Context_default_instance_;
    delete g_0000000141E11340;
    delete Context_ProgramInfo_default_instance_;
    delete Context_ProgramInfo_SdkInfo_default_instance_;
    delete g_0000000141E11308;
    delete g_0000000141E11348;
    delete g_0000000141E11338;
    delete g_0000000141E11330;
    delete g_0000000141E11328;
    delete g_0000000141E11320;
    delete g_0000000141E11318;
}
