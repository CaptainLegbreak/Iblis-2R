// Resizes an array of 56-byte entries to nCount: destroys the entries past it, or grows the storage (to exactly
// nCount when there was none, else by half again plus 8) and default-constructs the new entries. False when the
// size overflows or the storage cannot grow. Same as 0x140E689B0 for another entry type.
#include <new>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Entry_140E89B70;
struct Array_140E89B70
{
    Entry_140E89B70* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    int n10;                                // 0x10

    Array_140E89B70() : pEntries(nullptr), nCount(0), nCapacity(0), n10(0) {}
};
void sub_0000000140E89B70(Array_140E89B70* self);   // 0x0000000140E89B70

// A block freed through the free hook (or the default free).
struct Buffer_140F426D0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    int n10;                                // 0x10

    Buffer_140F426D0() : pData(nullptr), nCount(0), nCapacity(0), n10(0) {}
    ~Buffer_140F426D0()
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

struct Entry_140F426D0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    Buffer_140F426D0 tBuffer;               // 0x08
    Array_140E89B70 tArray;                 // 0x20

    Entry_140F426D0() : n00(0), n04(0) {}
    ~Entry_140F426D0()
    {
        sub_0000000140E89B70(&tArray);
    }
};

struct TripleArray_140E6AB90;
bool sub_0000000140E6AB90(TripleArray_140E6AB90* pArray, unsigned int nCount);   // 0x0000000140E6AB90

struct EntryArray_140F426D0
{
    Entry_140F426D0* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// 0x0000000140F426D0
bool sub_0000000140F426D0(EntryArray_140F426D0* pArray, unsigned int nNewCount)
{
    unsigned int nOldCount = pArray->nCount;
    unsigned int& nCount = nOldCount;
    if (nNewCount < nCount)
    {
        Entry_140F426D0* pEnd = pArray->pData + nCount;
        for (int i = (int)(nNewCount - nCount); i < 0; ++i)
            pEnd[i].~Entry_140F426D0();
    }
    else if (nNewCount > nCount)
    {
        if (!pArray->nCapacity)
        {
            if (!sub_0000000140E6AB90(reinterpret_cast<TripleArray_140E6AB90*>(pArray), nNewCount))
                return false;
        }
        else if (nNewCount > pArray->nCapacity)
        {
            unsigned int nGrow;
            if (!nNewCount)
                nGrow = 8;
            else
            {
                nGrow = nNewCount + 8 + (nNewCount >> 1);
                if (nGrow < nNewCount)
                    return false;
            }
            if (!sub_0000000140E6AB90(reinterpret_cast<TripleArray_140E6AB90*>(pArray), nGrow))
                return false;
        }
        Entry_140F426D0* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nCount - nNewCount); i < 0; ++i)
        {
            Entry_140F426D0* pEntry = &pEnd[i];
            if (pEntry)
                new (pEntry) Entry_140F426D0();
        }
    }
    pArray->nCount = nNewCount;
    return true;
}
