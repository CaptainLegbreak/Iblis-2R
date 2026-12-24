struct Adapter_140AB5FD0
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Adapter_140AB5FD0* sub_0000000140AB5FD0();   // 0x0000000140AB5FD0
extern void* g_000000014168A150[];   // 0x000000014168A150

struct sub_0000000140AC3D60_Link
{
    sub_0000000140AC3D60_Link* pNext;
    sub_0000000140AC3D60_Link* pPrev;
};

struct sub_0000000140AC3D60_Obj
{
    const void* pVtbl;
    char pad8[0x50];
    sub_0000000140AC3D60_Link link;
};

// Unlinks the object from its list, resets it, then frees it through the registry's allocator.
// 0x0000000140AC3D60
void sub_0000000140AC3D60(sub_0000000140AC3D60_Obj* pThis)
{
    sub_0000000140AC3D60_Link* pLink = &pThis->link;
    pLink->pPrev->pNext = pLink->pNext;
    pLink->pNext->pPrev = pLink->pPrev;
    pThis->pVtbl = (const char*)g_000000014168A150;
    pLink->pPrev = pLink;
    pLink->pNext = pLink;
    Adapter_140AB5FD0* pRegistry = sub_0000000140AB5FD0();
    pRegistry->pfnAlloc(pRegistry->pContext, pThis, 0, 0, false, 0, 0);
}
