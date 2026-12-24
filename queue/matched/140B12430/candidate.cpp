// Returns 1 when sub_0000000140B12790 succeeds, else the result of the fallback in the global table's slot at +0x20.
struct Table140B8C3A0
{
    void* apUnused[4];         // +0x00
    int (*pfnFallback)();      // +0x20
};

int sub_0000000140B12790();   // 0x0000000140B12790
extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

// 0x0000000140B12430
int sub_0000000140B12430()
{
    if (sub_0000000140B12790())
        return 1;
    return g_00000001418A9348->pfnFallback();
}
