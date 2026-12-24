typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the hook and this fallback are called with the same (pointer, 0) pair here; edx is zeroed for both

struct Slot_140FCA760;
void sub_0000000140FCA760(Slot_140FCA760* pSlots, int nUnused, int nLast);   // 0x0000000140FCA760

struct SlotArray_140FCA7F0
{
    Slot_140FCA760* pData;          // 0x00
    int nSize;                      // 0x08
    int nCapacity;                  // 0x0C

    ~SlotArray_140FCA7F0()
    {
        if (pData)
        {
            sub_0000000140FCA760(pData, 0, nSize);
            if (pData)
            {
                if (g_0000000141CF8068)
                    g_0000000141CF8068(pData, 0);
                else
                    sub_0000000140771F10(pData, 0);
                pData = 0;
            }
        }
    }
};
struct Entry_140FCA7F0
{
    long long nKey;                 // 0x00
    SlotArray_140FCA7F0 tSlots;     // 0x08
};

// Destroys the first nCount entries in place.
// 0x0000000140FCA7F0
void sub_0000000140FCA7F0(Entry_140FCA7F0* pEntries, int nUnused, int nCount)
{
    const unsigned long long nEnd = (unsigned int)nCount;
    for (long long i = -nCount; i < 0; ++i)
        pEntries[nEnd + i].~Entry_140FCA7F0();
}
