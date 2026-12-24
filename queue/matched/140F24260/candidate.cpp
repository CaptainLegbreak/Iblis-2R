typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x0000000140771E50
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct List_140F24260
{
    char aData[0x10];
};
void sub_0000000140797890(List_140F24260* pList);   // 0x0000000140797890
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern void* g_0000000141669DA0[];   // 0x0000000141669DA0
// The derived vtable: the linker folded it with the base one, so both names sit at the same address.
extern void* vt_Object_0000000140F242E0[];   // 0x0000000141669DA0

struct Object_0000000140F242E0
{
    void** volatile pVtbl;               // 0x00
    List_140F24260 tFirst;               // 0x08
    List_140F24260 tSecond;              // 0x18
};

extern Object_0000000140F242E0* g_0000000141D1FE20;   // 0x0000000141D1FE20

// Creates the global manager (two empty lists); returns false and clears the global when the allocation fails.
// 0x0000000140F24260
bool sub_0000000140F24260()
{
    AllocHook_140772820 pfnAlloc = g_0000000141CF8060;
    Object_0000000140F242E0* p = static_cast<Object_0000000140F242E0*>(pfnAlloc ? pfnAlloc(0x28, 8, 0) : sub_0000000140771E50(0x28, 8, 0));
    if (p)
    {
        p->pVtbl = g_0000000141669DA0;
        sub_0000000140797890(&p->tFirst);
        sub_0000000140797890(&p->tSecond);
        g_0000000141D1FE20 = p;
        p->pVtbl = vt_Object_0000000140F242E0;
        return true;
    }
    g_0000000141D1FE20 = 0;
    return false;
}
