// Deletes owned global objects through their virtual destructors, in order (an atexit teardown).
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141E10958;   // 0x0000000141E10958
extern IProvider* g_0000000141E10940;   // 0x0000000141E10940
extern IProvider* g_0000000141E10950;   // 0x0000000141E10950
extern IProvider* g_0000000141E10938;   // 0x0000000141E10938
extern IProvider* g_0000000141E10960;   // 0x0000000141E10960
extern IProvider* g_0000000141E10948;   // 0x0000000141E10948

// 0x000000014140FB00
void sub_000000014140FB00()
{
    delete g_0000000141E10958;
    delete g_0000000141E10940;
    delete g_0000000141E10950;
    delete g_0000000141E10938;
    delete g_0000000141E10960;
    delete g_0000000141E10948;
}
