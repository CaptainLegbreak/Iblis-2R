extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_140775010
{
    virtual ~Counted_140775010();
    long volatile nRefs;            // 0x08
};

// Drops the references held in ppItems[nFirst] up to ppItems[nEnd - 1], freeing each object whose count reaches zero.
// 0x0000000140775010
void sub_0000000140775010(Counted_140775010** ppItems, int nFirst, int nEnd)
{
    Counted_140775010** ppEnd = ppItems + (unsigned int)nEnd;
    for (long long i = nFirst - nEnd; i < 0; i++)
    {
        Counted_140775010* pItem = ppEnd[i];
        if (pItem && _InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
        {
            pItem->~Counted_140775010();
            if (g_0000000141CF8068)
            {
                g_0000000141CF8068(pItem, 0);
            }
            else
            {
                sub_0000000140771F10(pItem, 0);
            }
        }
    }
}
