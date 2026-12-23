extern "C" long _InterlockedDecrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedDecrement)

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Shared_140F53C40
{
    char unk0x00[0x0C];
    long volatile nRefs;                    // 0x0C
};

struct Array_140F53C40
{
    Shared_140F53C40** ppItems;             // 0x00
    int nCount;                             // 0x08
};

// Drops one reference on every item (indexed back from the end), then frees the item array and clears it.
// 0x0000000140F53C40
void sub_0000000140F53C40(Array_140F53C40* pArray)
{
    if (pArray->ppItems)
    {
        unsigned int nCount = pArray->nCount;
        Shared_140F53C40** ppEnd = pArray->ppItems + nCount;
        for (long long i = -(int)nCount; i < 0; ++i)
        {
            if (ppEnd[i])
                _InterlockedDecrement(&ppEnd[i]->nRefs);
        }
        if (pArray->ppItems)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pArray->ppItems, 0);
            else
                sub_00000001407E3030(pArray->ppItems, 0);
            pArray->ppItems = nullptr;
        }
    }
}
