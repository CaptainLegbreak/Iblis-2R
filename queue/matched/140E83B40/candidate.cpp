typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Buffer_140E83B40
{
    void* pData;                    // 0x00
    unsigned int nSize;             // 0x08
    unsigned int nCapacity;         // 0x0C

    ~Buffer_140E83B40()
    {
        if (pData)
        {
            if (g_0000000141CF8068)
                g_0000000141CF8068(pData, 0);
            else
                sub_0000000140771F10(pData, 0);
            pData = 0;
        }
    }
};

struct Entry_140E83B40
{
    long long nKey;                 // 0x00
    Buffer_140E83B40 tFirst;        // 0x08
    Buffer_140E83B40 tSecond;       // 0x18
};

// Destroys the entries from nNewCount up to nOldCount in place.
// 0x0000000140E83B40
void sub_0000000140E83B40(Entry_140E83B40* pEntries, int nNewCount, unsigned int nOldCount)
{
    Entry_140E83B40* pEnd = pEntries + nOldCount;
    for (int i = nNewCount - nOldCount; i < 0; ++i)
        pEnd[i].~Entry_140E83B40();
}
