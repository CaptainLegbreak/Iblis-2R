// Deletes two global objects through their virtual destructors (an atexit destructor of a pair of owned globals).
struct IProvider
{
    virtual ~IProvider();
};

extern IProvider* g_0000000141D217F0;   // 0x0000000141D217F0
extern IProvider* g_0000000141D217F8;   // 0x0000000141D217F8

// 0x000000014138F700
void sub_000000014138F700()
{
    delete g_0000000141D217F0;
    delete g_0000000141D217F8;
}
