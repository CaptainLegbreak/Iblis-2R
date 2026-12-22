#include <new>

extern int g_0000000141D38140;   // 0x0000000141D38140

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Array_1407E61B0
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_00000001407E61B0(Array_1407E61B0* pArray, unsigned int nCount);   // 0x00000001407E61B0

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);

struct Object_14108E510
{
    void (**pVtbl)(Object_14108E510* pThis, int nFlags);   // 0x00: slot 0 destroys
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_14108E510
{
    Object_14108E510* p;

    Ref_14108E510(const Ref_14108E510& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    __forceinline ~Ref_14108E510()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            Object_14108E510* pObject = p;
            pObject->pVtbl[0](pObject, 0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(pObject, 0);
            else
                sub_00000001407E3030(pObject, 0);
        }
    }
};

struct Index_14108E510
{
    int nIndex;

    Index_14108E510(int n) : nIndex(n) {}
    Index_14108E510(const Index_14108E510& t) : nIndex(t.nIndex) {}
};

// A reference with the index it was stored at.
struct Entry_14108E510
{
    Ref_14108E510 tRef;                     // 0x00
    int nIndex;                             // 0x08

    Entry_14108E510(const Ref_14108E510& t, int n) : tRef(t), nIndex(n) {}
};

// A hash table of entries.
struct Map_14108E510
{
    void* pSlots;                           // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nCount;                    // 0x0C

    bool sub_000000014108E850(unsigned int nCapacity);
    void sub_000000014108E770(Index_14108E510* pIndex, const Entry_14108E510* pEntry);

    __forceinline int Insert(Index_14108E510* pSlot, const Entry_14108E510& tEntry)
    {
        if (tEntry.nIndex < 0)
            return g_0000000141D38140;
        if (nCount * 2 + 1 > nCapacity)
        {
            unsigned int nNew = nCapacity * 2;
            if (!sub_000000014108E850(nNew >= 0x20 ? nNew : 0x20))
                return g_0000000141D38140;
        }
        sub_000000014108E770(pSlot, &tEntry);
        return pSlot->nIndex;
    }
};
// 0x000000014108E850 bool Map_14108E510::sub_000000014108E850(unsigned int)
// 0x000000014108E770 void Map_14108E510::sub_000000014108E770(Index_14108E510*, const Entry_14108E510*)

// A list of counted references with a table from reference to index.
struct List_14108E510
{
    typedef Ref_14108E510 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    Map_14108E510 tMap;                     // 0x10

    __forceinline Index_14108E510 Append(const Element& tValue)
    {
        unsigned int nIndex = nSize;
        if (nIndex >= nCapacity)
        {
            unsigned int nNewSize = nIndex + 1;
            unsigned int nGrow;
            if (!nNewSize)
                nGrow = nNewSize + 8;
            else
            {
                nGrow = nNewSize + 8 + (nNewSize >> 1);
                if (nGrow < nNewSize)
                    return g_0000000141D38140;
            }
            if (!sub_00000001407E61B0((Array_1407E61B0*)this, nGrow))
                return g_0000000141D38140;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }

    Index_14108E510 sub_000000014108E510(const Ref_14108E510& tRef);
};

// Appends the reference and records its index in the table; returns the index, or the one that means none.
// 0x000000014108E510
Index_14108E510 List_14108E510::sub_000000014108E510(const Ref_14108E510& tRef)
{
    Index_14108E510 tSlot(0);
    Index_14108E510 tIndex = Append(tRef);
    int nResult = tIndex.nIndex != g_0000000141D38140 ? tMap.Insert(&tSlot, Entry_14108E510(tRef, tIndex.nIndex)) : g_0000000141D38140;
    bool bOk = nResult != g_0000000141D38140;
    if (bOk)
        return tIndex;
    return g_0000000141D38140;
}
