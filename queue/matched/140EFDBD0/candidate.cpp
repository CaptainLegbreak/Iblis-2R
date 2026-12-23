// Clears the object, then releases each reference in its trailing pointer array (aligned after the 16-byte header).

extern "C" long __cdecl _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

struct RefObject_140EFDBD0
{
    virtual void Slot0();
    virtual void Release();
    long volatile nRefs;                        // 0x08
};

struct Batch_140EFEE40
{
    char aUnk00[0x0C];
    unsigned int nCount;                        // 0x0C
};

void sub_0000000140EFEE40(Batch_140EFEE40* pBatch);   // 0x0000000140EFEE40

// 0x0000000140EFDBD0
void sub_0000000140EFDBD0(Batch_140EFEE40* pArray, void* pUnused)
{
    sub_0000000140EFEE40(pArray);
    RefObject_140EFDBD0** ppItems = (RefObject_140EFDBD0**)(((unsigned long long)pArray + 0x17) & ~7ull);
    RefObject_140EFDBD0** ppEnd = ppItems + pArray->nCount;
    for (int i = -(int)pArray->nCount; i < 0; ++i)
    {
        RefObject_140EFDBD0* pItem = ppEnd[i];
        if (pItem && _InterlockedDecrement(&pItem->nRefs) == 0)
            pItem->Release();
    }
}
