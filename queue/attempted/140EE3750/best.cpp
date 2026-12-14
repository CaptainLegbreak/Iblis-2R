typedef void (*Free_140EE3750)(void* pMemory, int nFlags);
extern Free_140EE3750 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Entry_140EE3750
{
    void* pData;                            // 0x00
    char unk0x08[0x08];                     // 0x08
};

struct Array_140EE3750
{
    Entry_140EE3750* pEntries;              // 0x00
    int nCount;                             // 0x08

    void SetCount(int nNewCount)
    {
        int nDelta = nNewCount - nCount;
        if (nDelta < 0)
        {
            Entry_140EE3750* pEntry = &pEntries[nCount + nDelta];
            for (long long i = -(long long)nDelta; i != 0; --i, ++pEntry)
            {
                if (pEntry->pData)
                {
                    if (g_0000000141DE7278)
                        g_0000000141DE7278(pEntry->pData, 0);
                    else
                        sub_00000001407E3030(pEntry->pData, 0);
                    pEntry->pData = nullptr;
                }
            }
        }
        nCount = nNewCount;
    }
};

// Frees every entry's buffer and empties the array.
// 0x0000000140EE3750
void sub_0000000140EE3750(Array_140EE3750* pArray)
{
    pArray->SetCount(0);
}
