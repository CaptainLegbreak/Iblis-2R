// Returns 1 when sub_0000000140B8C700 succeeds, else the result of the fallback in the global table's slot at +0x20.
struct Table140B8C3A0
{
    void* apUnused[4];         // +0x00
    int (*pfnFallback)();      // +0x20
};

int sub_0000000140B8C700();   // 0x0000000140B8C700
extern Table140B8C3A0* g_0000000141998608;   // 0x0000000141998608

// 0x0000000140B8C3A0
int sub_0000000140B8C3A0()
{
    if (sub_0000000140B8C700())
        return 1;
    return g_0000000141998608->pfnFallback();
}
