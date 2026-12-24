typedef void (*Free_140E5F480)(void* pMemory, int nFlags);
extern Free_140E5F480 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Entry_140E5F480
{
    void* pData;                            // 0x00
    char unk0x08[0x08];                     // 0x08
};

struct Array_140E5F480
{
    Entry_140E5F480* pEntries;              // 0x00
    int nCount;                             // 0x08

    void SetCount(int nNewCount)
    {
        int nDelta = nNewCount - nCount;
        if (nDelta < 0)
        {
            Entry_140E5F480* pEntry = &pEntries[nCount + nDelta];
            for (long long i = -(long long)nDelta; i != 0; --i, ++pEntry)
            {
                if (pEntry->pData)
                {
                    if (g_0000000141CF8068)
                        g_0000000141CF8068(pEntry->pData, 0);
                    else
                        sub_0000000140771F10(pEntry->pData, 0);
                    pEntry->pData = nullptr;
                }
            }
        }
        nCount = nNewCount;
    }
};

// Frees every entry's buffer and empties the array.
// 0x0000000140E5F480
void sub_0000000140E5F480(Array_140E5F480* pArray)
{
    pArray->SetCount(0);
}
