// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct Deletable_00000001413878E0
{
    virtual ~Deletable_00000001413878E0();
};

extern Deletable_00000001413878E0* g_0000000141D217A0;   // 0x0000000141D217A0
extern Deletable_00000001413878E0* g_0000000141D21798;   // 0x0000000141D21798
extern Deletable_00000001413878E0* g_0000000141D217A8;   // 0x0000000141D217A8

// 0x00000001413878E0
void sub_00000001413878E0()
{
    delete g_0000000141D217A0;
    delete g_0000000141D21798;
    delete g_0000000141D217A8;
}
