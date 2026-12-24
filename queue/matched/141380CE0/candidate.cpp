// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D21740;   // 0x0000000141D21740
extern IProvider* g_0000000141D21750;   // 0x0000000141D21750
extern IProvider* g_0000000141D21730;   // 0x0000000141D21730
extern IProvider* g_0000000141D21748;   // 0x0000000141D21748
extern IProvider* g_0000000141D21728;   // 0x0000000141D21728
extern IProvider* g_0000000141D21738;   // 0x0000000141D21738

// 0x0000000141380CE0
void sub_0000000141380CE0()
{
    delete g_0000000141D21740;
    delete g_0000000141D21750;
    delete g_0000000141D21730;
    delete g_0000000141D21748;
    delete g_0000000141D21728;
    delete g_0000000141D21738;
}
