extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140ECF910
{
    char unk0x00[0x0C];
    long volatile nRefs;                    // 0x0C
};

struct Array_140ECF910
{
    Shared_140ECF910** ppItems;             // 0x00
    int nCount;                             // 0x08
};

// Drops one reference on every item (indexed back from the end), then frees the item array and clears it.
// 0x0000000140ECF910
void sub_0000000140ECF910(Array_140ECF910* pArray)
{
    if (pArray->ppItems)
    {
        unsigned int nCount = pArray->nCount;
        Shared_140ECF910** ppEnd = pArray->ppItems + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
        {
            if (ppEnd[i])
                _InterlockedDecrement(&ppEnd[i]->nRefs);
        }
        if (pArray->ppItems)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pArray->ppItems, 0);
            else
                sub_0000000140771F10(pArray->ppItems, 0);
            pArray->ppItems = nullptr;
        }
    }
}
