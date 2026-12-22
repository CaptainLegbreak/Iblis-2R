extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern long volatile g_0000000141EBB248;   // 0x0000000141EBB248

struct Entry
{
    char aUnk00[0x10];
    unsigned int nType;                     // 0x10
};
Entry* sub_000000014107B220(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x000000014107B220
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback();
};

// Looks the entry up and gives it when it is of this type, whose number is taken on first use; the provider's own entry otherwise.
// 0x0000000140FD3C00
Entry* sub_0000000140FD3C00(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond)
{
    Entry* pEntry = sub_000000014107B220(pContext, nFirst, nSecond);
    if (pEntry)
    {
        static const long s_nType = _InterlockedExchangeAdd(&g_0000000141EBB248, 1);
        if (pEntry->nType == static_cast<unsigned int>(s_nType))
            return pEntry;
    }
    return pSelf->Fallback();
}
