struct Adapter_140B2F040
{
    void* p0;
    void* (*pfnAlloc)(void* pContext, void* pMemory, unsigned long long nSize, unsigned long long nAlign, bool bFlag, const char* szTag, int nExtra);
    void* pContext;
};

Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
extern void* g_0000000141777478[];   // 0x0000000141777478

struct sub_0000000140B3DD20_Link
{
    sub_0000000140B3DD20_Link* pNext;
    sub_0000000140B3DD20_Link* pPrev;
};

struct sub_0000000140B3DD20_Obj
{
    const void* pVtbl;
    char pad8[0x50];
    sub_0000000140B3DD20_Link link;
};

// Unlinks the object from its list, resets it, then frees it through the registry's allocator.
// 0x0000000140B3DD20
void sub_0000000140B3DD20(sub_0000000140B3DD20_Obj* pThis)
{
    sub_0000000140B3DD20_Link* pLink = &pThis->link;
    pLink->pPrev->pNext = pLink->pNext;
    pLink->pNext->pPrev = pLink->pPrev;
    pThis->pVtbl = (const char*)g_0000000141777478;
    pLink->pPrev = pLink;
    pLink->pNext = pLink;
    Adapter_140B2F040* pRegistry = sub_0000000140B2F040();
    pRegistry->pfnAlloc(pRegistry->pContext, pThis, 0, 0, false, 0, 0);
}
