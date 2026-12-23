typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Buffer_140F07E70
{
    void* pData;                    // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    ~Buffer_140F07E70()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = 0;
        }
    }
};

struct Entry_140F07E70
{
    long long nKey;                 // 0x00
    Buffer_140F07E70 tFirst;        // 0x08
    Buffer_140F07E70 tSecond;       // 0x18
};

// Destroys the entries from nNewCount up to nOldCount in place.
// 0x0000000140F07E70
void sub_0000000140F07E70(Entry_140F07E70* pEntries, int nNewCount, unsigned int nOldCount)
{
    Entry_140F07E70* pEnd = pEntries + nOldCount;
    for (int i = nNewCount - nOldCount; i < 0; ++i)
        pEnd[i].~Entry_140F07E70();
}
