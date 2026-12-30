typedef void (*FreeHook_140E5F480)(void* pMemory, int nFlags);
extern FreeHook_140E5F480 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the fallback free is called the same way as the free hook, with a zero flag in edx

struct Entry_140E5F480
{
    void* pData;                            // 0x00
    char unk0x08[0x08];                     // 0x08

    ~Entry_140E5F480()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = nullptr;
        }
    }
};

struct Array_140E5F480
{
    Entry_140E5F480* pEntries;              // 0x00
    unsigned int nCount;                         // 0x08

    void SetCount(unsigned int nNewCount)
    {
        const unsigned int nOld = nCount;
        Entry_140E5F480* pEnd = pEntries + nOld;
        for (int i = (int)(nNewCount - nOld); i < 0; ++i)
            pEnd[i].~Entry_140E5F480();
        nCount = nNewCount;
    }
};

// Frees every entry's buffer and empties the array.
// 0x0000000140E5F480
void sub_0000000140E5F480(Array_140E5F480* pArray)
{
    pArray->SetCount(0);
}
