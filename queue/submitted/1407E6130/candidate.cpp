extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_00000001407EC470)(void* pMemory, int nFlags);
extern Free_00000001407EC470 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Counted_1407E6130
{
    virtual ~Counted_1407E6130();
    long volatile nRefs;            // 0x08
};

// Drops the references held in ppItems[nFirst] up to ppItems[nEnd - 1], freeing each object whose count reaches zero.
// 0x00000001407E6130
void sub_00000001407E6130(Counted_1407E6130** ppItems, int nFirst, int nEnd)
{
    Counted_1407E6130** ppEnd = ppItems + (unsigned int)nEnd;
    for (long long i = nFirst - nEnd; i < 0; i++)
    {
        Counted_1407E6130* pItem = ppEnd[i];
        if (pItem && _InterlockedExchangeAdd(&pItem->nRefs, -1) == 1)
        {
            pItem->~Counted_1407E6130();
            if (g_0000000141DE7278)
            {
                g_0000000141DE7278(pItem, 0);
            }
            else
            {
                sub_00000001407E3030(pItem, 0);
            }
        }
    }
}
