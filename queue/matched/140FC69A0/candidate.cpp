// Resizes an array of 56-byte entries to nCount: destroys the entries past it, or grows the storage (to exactly
// nCount when there was none, else by half again plus 8) and default-constructs the new entries. False when the
// size overflows or the storage cannot grow. Same as 0x140EECCE0 for another entry type.
#include <new>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Entry_140F0DEA0;
struct Array_140F0DEA0
{
    Entry_140F0DEA0* pEntries;              // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    int n10;                                // 0x10

    Array_140F0DEA0() : pEntries(nullptr), nCount(0), nCapacity(0), n10(0) {}
};
void sub_0000000140F0DEA0(Array_140F0DEA0* self);   // 0x0000000140F0DEA0

// A block freed through the free hook (or the default free).
struct Buffer_140FC69A0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
    int n10;                                // 0x10

    Buffer_140FC69A0() : pData(nullptr), nCount(0), nCapacity(0), n10(0) {}
    ~Buffer_140FC69A0()
    {
        if (pData)
        {
            if (g_0000000141DE7278)
                g_0000000141DE7278(pData, 0);
            else
                sub_00000001407E3030(pData, 0);
            pData = nullptr;
        }
    }
};

struct Entry_140FC69A0
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    Buffer_140FC69A0 tBuffer;               // 0x08
    Array_140F0DEA0 tArray;                 // 0x20

    Entry_140FC69A0() : n00(0), n04(0) {}
    ~Entry_140FC69A0()
    {
        sub_0000000140F0DEA0(&tArray);
    }
};

struct TripleArray_140EEEEC0;
bool sub_0000000140EEEEC0(TripleArray_140EEEEC0* pArray, unsigned int nCount);   // 0x0000000140EEEEC0

struct EntryArray_140FC69A0
{
    Entry_140FC69A0* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C
};

// 0x0000000140FC69A0
bool sub_0000000140FC69A0(EntryArray_140FC69A0* pArray, unsigned int nNewCount)
{
    unsigned int nOldCount = pArray->nCount;
    unsigned int& nCount = nOldCount;
    if (nNewCount < nCount)
    {
        Entry_140FC69A0* pEnd = pArray->pData + nCount;
        for (int i = (int)(nNewCount - nCount); i < 0; ++i)
            pEnd[i].~Entry_140FC69A0();
    }
    else if (nNewCount > nCount)
    {
        if (!pArray->nCapacity)
        {
            if (!sub_0000000140EEEEC0(reinterpret_cast<TripleArray_140EEEEC0*>(pArray), nNewCount))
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
            if (!sub_0000000140EEEEC0(reinterpret_cast<TripleArray_140EEEEC0*>(pArray), nGrow))
                return false;
        }
        Entry_140FC69A0* pEnd = pArray->pData + nNewCount;
        for (int i = (int)(nCount - nNewCount); i < 0; ++i)
        {
            Entry_140FC69A0* pEntry = &pEnd[i];
            if (pEntry)
                new (pEntry) Entry_140FC69A0();
        }
    }
    pArray->nCount = nNewCount;
    return true;
}
