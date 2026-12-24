// Returns 2 when sub_0000000140B12790 succeeds, else the result of the fallback in the global table's slot at +0x68.
struct Table140B8C3A0
{
    void* apUnused[4];                  // +0x00
    int (*pfnFallback)();               // +0x20
    void* apUnused28[9];                // +0x28
    int (*pfnFallback70)(void*, int);   // +0x70
};
typedef int (*Fallback68_140B124C0)(void* pFirst, void* pSecond, int nValue, void* pFourth);

int sub_0000000140B12790();   // 0x0000000140B12790
extern Table140B8C3A0* g_00000001418A9348;   // 0x00000001418A9348

// 0x0000000140B124C0
int sub_0000000140B124C0(void* pFirst, void* pSecond, int nValue, void* pFourth)
{
    if (sub_0000000140B12790())
        return 2;
    return ((Fallback68_140B124C0)g_00000001418A9348->apUnused28[8])(pFirst, pSecond, nValue, pFourth);
}
