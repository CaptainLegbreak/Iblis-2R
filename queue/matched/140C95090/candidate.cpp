extern void* g_00000001417A5CD0[];   // 0x00000001417a5cd0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140D76070(void* pThis);   // 0x0000000140D76070
void sub_0000000140724520(void* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pThis);   // 0x0000000140A7CCF0

struct Object_0000000140C95090
{
    void** volatile pVtbl;    // +0x00
    char aBase[0x40];         // +0x08
    char aMember[0x68];       // +0x48
};

// 0x0000000140C95090
void sub_0000000140C95090(Object_0000000140C95090* pFirst, Object_0000000140C95090* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->pVtbl = g_00000001417A5CD0;
        sub_0000000140D76070(pFirst);
        sub_0000000140724520(pFirst->aMember);
        sub_0000000140A7CCF0(pFirst->aBase);
        pFirst->pVtbl = (void**)g_000000014176C5F0;
    }
}
