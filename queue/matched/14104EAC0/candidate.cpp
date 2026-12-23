typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Slot_14104EA30;
void sub_000000014104EA30(Slot_14104EA30* pSlots, int nUnused, int nLast);   // 0x000000014104EA30

struct SlotArray_14104EAC0
{
    Slot_14104EA30* pData;          // 0x00
    int nSize;                      // 0x08
    int nCapacity;                  // 0x0C

    ~SlotArray_14104EAC0()
    {
        if (pData)
        {
            sub_000000014104EA30(pData, 0, nSize);
            if (pData)
            {
                if (g_0000000141DE7278)
                    g_0000000141DE7278(pData, 0);
                else
                    sub_00000001407E3030(pData, 0);
                pData = 0;
            }
        }
    }
};
struct Entry_14104EAC0
{
    long long nKey;                 // 0x00
    SlotArray_14104EAC0 tSlots;     // 0x08
};

// Destroys the first nCount entries in place.
// 0x000000014104EAC0
void sub_000000014104EAC0(Entry_14104EAC0* pEntries, int nUnused, int nCount)
{
    const unsigned long long nEnd = (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        pEntries[nEnd + i].~Entry_14104EAC0();
}
