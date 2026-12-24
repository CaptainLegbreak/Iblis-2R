// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_0000000141482FB0
{
    virtual ~Deletable_0000000141482FB0();
};

extern Deletable_0000000141482FB0* Context_default_instance_;   // 0x0000000141D22130
extern Deletable_0000000141482FB0* g_0000000141D220F0;   // 0x0000000141D220F0
extern Deletable_0000000141482FB0* Context_ProgramInfo_default_instance_;   // 0x0000000141D22138
extern Deletable_0000000141482FB0* Context_ProgramInfo_SdkInfo_default_instance_;   // 0x0000000141D22120
extern Deletable_0000000141482FB0* g_0000000141D22118;   // 0x0000000141D22118
extern Deletable_0000000141482FB0* g_0000000141D220F8;   // 0x0000000141D220F8
extern Deletable_0000000141482FB0* g_0000000141D220E8;   // 0x0000000141D220E8
extern Deletable_0000000141482FB0* g_0000000141D22108;   // 0x0000000141D22108
extern Deletable_0000000141482FB0* g_0000000141D22110;   // 0x0000000141D22110
extern Deletable_0000000141482FB0* g_0000000141D22100;   // 0x0000000141D22100
extern Deletable_0000000141482FB0* g_0000000141D22128;   // 0x0000000141D22128

// 0x0000000141482FB0
void sub_0000000141482FB0()
{
    delete Context_default_instance_;
    delete g_0000000141D220F0;
    delete Context_ProgramInfo_default_instance_;
    delete Context_ProgramInfo_SdkInfo_default_instance_;
    delete g_0000000141D22118;
    delete g_0000000141D220F8;
    delete g_0000000141D220E8;
    delete g_0000000141D22108;
    delete g_0000000141D22110;
    delete g_0000000141D22100;
    delete g_0000000141D22128;
}
