typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);

extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags); // 0x00000001407E2F70
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct List_140FA8590
{
    char aData[0x10];
};
void sub_00000001408089B0(List_140FA8590* pList);   // 0x00000001408089B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

extern void* g_0000000141756EE0[];   // 0x0000000141756EE0
// The derived vtable: the linker folded it with the base one, so both names sit at the same address.
extern void* vt_Object_0000000140FA8610[];   // 0x0000000141756EE0

struct Object_0000000140FA8610
{
    void** volatile pVtbl;               // 0x00
    List_140FA8590 tFirst;               // 0x08
    List_140FA8590 tSecond;              // 0x18
};

extern Object_0000000140FA8610* g_0000000141E0F050;   // 0x0000000141E0F050

// Creates the global manager (two empty lists); returns false and clears the global when the allocation fails.
// 0x0000000140FA8590
bool sub_0000000140FA8590()
{
    AllocHook_1407E3940 pfnAlloc = g_0000000141DE7268;
    Object_0000000140FA8610* p = static_cast<Object_0000000140FA8610*>(pfnAlloc ? pfnAlloc(0x28, 8, 0) : sub_00000001407E2F70(0x28, 8, 0));
    if (p)
    {
        p->pVtbl = g_0000000141756EE0;
        sub_00000001408089B0(&p->tFirst);
        sub_00000001408089B0(&p->tSecond);
        g_0000000141E0F050 = p;
        p->pVtbl = vt_Object_0000000140FA8610;
        return true;
    }
    g_0000000141E0F050 = 0;
    return false;
}
