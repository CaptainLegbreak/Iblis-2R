extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Adapter_140B2F0D0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
    void* (*pfnAlloc)(void* pContext, unsigned long long nFlags, unsigned long long nSize, int nAlign, bool bZero, const char* szFile, int nLine);   // 0x08
    void* pContext;                                                                                                                                  // 0x10
};

Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Entry_140B4AD50
{
    void* aValues[3];
};

// Doubles the array's capacity: allocates the larger block, copies the entries over and frees the old block.
// 0x0000000140B4AD50
unsigned int sub_0000000140B4AD50(Entry_140B4AD50** ppData, unsigned int nCount)
{
    unsigned int nCapacity = nCount * 2;
    Adapter_140B2F0D0* pHooks = sub_0000000140B2F0D0();
    Entry_140B4AD50* pNew = (Entry_140B4AD50*)pHooks->pfnAlloc(pHooks->pContext, 0, nCapacity * sizeof(Entry_140B4AD50), 8, true, g_00000001415F6C40, 0);
    memcpy(pNew, *ppData, nCount * sizeof(Entry_140B4AD50));
    Entry_140B4AD50* pOld = *ppData;
    sub_0000000140B2F0D0()->Free(pOld);
    *ppData = pNew;
    return nCapacity;
}
