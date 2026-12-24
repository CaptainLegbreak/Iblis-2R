// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D21800;   // 0x0000000141D21800
extern IProvider* g_0000000141D21808;   // 0x0000000141D21808
extern IProvider* g_0000000141D21810;   // 0x0000000141D21810

// 0x00000001413915A0
void sub_00000001413915A0()
{
    delete g_0000000141D21800;
    delete g_0000000141D21808;
    delete g_0000000141D21810;
}
