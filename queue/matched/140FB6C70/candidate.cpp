// A constructor: vtable, a 0x804-byte buffer allocated 64-byte aligned through the allocation hook, then init.
typedef void* (*AllocHook_1407E3940)(unsigned long long nSize, unsigned long long nAlign, int nFlags);
extern AllocHook_1407E3940 g_0000000141DE7268; // 0x0000000141DE7268
void* sub_00000001407E2F70(unsigned long long nSize, unsigned long long nAlign, int nFlags);   // 0x00000001407E2F70
extern void* g_00000001417B8FC0[];   // 0x00000001417B8FC0

struct Object_140FB6C70
{
    void** pVtable;
    void* pBuffer;
};
void sub_0000000140FB6D50(Object_140FB6C70* pThis, void* pArg);   // 0x0000000140FB6D50
// iblis: differs 0x140FB6E10's autogen thunk declares it void(); here rcx=this and rdx=pArg are passed in

// 0x0000000140FB6C70
Object_140FB6C70* sub_0000000140FB6C70(Object_140FB6C70* pThis, void* pArg)
{
    pThis->pVtable = g_00000001417B8FC0;
    pThis->pBuffer = nullptr;
    void* pMemory;
    if (g_0000000141DE7268)
        pMemory = g_0000000141DE7268(0x804, 0x40, 0);
    else
        pMemory = sub_00000001407E2F70(0x804, 0x40, 0);
    pThis->pBuffer = pMemory;
    sub_0000000140FB6D50(pThis, pArg);
    return pThis;
}
