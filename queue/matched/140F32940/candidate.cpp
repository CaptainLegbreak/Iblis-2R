// A constructor: vtable, a 0x804-byte buffer allocated 64-byte aligned through the allocation hook, then init.
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060; // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x0000000140771E50
extern void* g_00000001416CB9E0[];   // 0x00000001416CB9E0

struct Object_140F32940
{
    void** pVtable;
    void* pBuffer;
};
void Refill(Object_140F32940* pThis, void* pArg);   // 0x0000000140F32A20
// iblis: differs 0x140F32AE0's autogen thunk declares it void(); here rcx=this and rdx=pArg are passed in

// 0x0000000140F32940
Object_140F32940* sub_0000000140F32940(Object_140F32940* pThis, void* pArg)
{
    pThis->pVtable = g_00000001416CB9E0;
    pThis->pBuffer = nullptr;
    void* pMemory;
    if (g_0000000141CF8060)
        pMemory = g_0000000141CF8060(0x804, 0x40, 0);
    else
        pMemory = sub_0000000140771E50(0x804, 0x40, 0);
    pThis->pBuffer = pMemory;
    Refill(pThis, pArg);
    return pThis;
}
