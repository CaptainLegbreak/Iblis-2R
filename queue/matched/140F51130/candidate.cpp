extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
extern long volatile g_0000000141DCBE74;   // 0x0000000141DCBE74

struct Entry
{
    char aUnk00[0x10];
    unsigned int nType;                     // 0x10
};
Entry* sub_0000000140FF6F50(void* pContext, unsigned int nFirst, unsigned int nSecond);   // 0x0000000140FF6F50
struct Provider
{
    virtual void Slot0();
    virtual Entry* Fallback();
};

// Looks the entry up and gives it when it is of this type, whose number is taken on first use; the provider's own entry otherwise.
// 0x0000000140F51130
Entry* sub_0000000140F51130(Provider* pSelf, void* pContext, unsigned int nFirst, unsigned int nSecond)
{
    Entry* pEntry = sub_0000000140FF6F50(pContext, nFirst, nSecond);
    if (pEntry)
    {
        static const long s_nType = _InterlockedExchangeAdd(&g_0000000141DCBE74, 1);
        if (pEntry->nType == static_cast<unsigned int>(s_nType))
            return pEntry;
    }
    return pSelf->Fallback();
}
