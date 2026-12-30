typedef void (*Free_140EFFDE0)(void* pMemory, int nFlags);
extern Free_140EFFDE0 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Entry_140EFFDE0
{
    void* pData;                            // 0x00
    char unk0x08[0x08];                     // 0x08
};

struct Array_140EFFDE0
{
    Entry_140EFFDE0* pEntries;              // 0x00
    unsigned int nCount;                         // 0x08

    void SetCount(unsigned int nNewCount)
    {
        const unsigned int nOld = nCount;
        Entry_140EFFDE0* pEnd = pEntries + nOld;
        for (long long i = (int)(nNewCount - nOld); i < 0; ++i)
        {
            Entry_140EFFDE0* pEntry = &pEnd[i];
            if (pEntry->pData)
            {
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pEntry->pData, 0);
                else
                    sub_0000000140771F10(pEntry->pData, 0);
                pEntry->pData = nullptr;
            }
        }
        nCount = nNewCount;
    }
};

struct Owner_140EFFDE0
{
    char unk0x00[0x48];
    int nUsed;                              // 0x48
    char unk0x4C[0x04];
    Array_140EFFDE0 tArray;                 // 0x50
    int nCursor;                            // 0x60
};

#pragma pack(pop)
// Clears the counters, frees every entry's buffer and empties the array.
// 0x0000000140EFFDE0
void sub_0000000140EFFDE0(Owner_140EFFDE0* pOwner)
{
    pOwner->nUsed = 0;
    pOwner->tArray.SetCount(0);
    pOwner->nCursor = 0;
}
