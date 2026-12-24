#include <new>

extern int g_0000000141C48F60;   // 0x0000000141C48F60

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

struct Array_140775090
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
};
bool sub_0000000140775090(Array_140775090* pArray, unsigned int nCount);   // 0x0000000140775090

extern "C" long _InterlockedIncrement(long volatile* pValue);
extern "C" long _InterlockedExchangeAdd(long volatile* pValue, long nAdd);

struct Object_14100A240
{
    void (**pVtbl)(Object_14100A240* pThis, int nFlags);   // 0x00: slot 0 destroys
    long volatile nRefs;                    // 0x08
};

// A counted pointer.
struct Ref_14100A240
{
    Object_14100A240* p;

    Ref_14100A240(const Ref_14100A240& t) : p(t.p) { if (p) _InterlockedIncrement(&p->nRefs); }
    __forceinline ~Ref_14100A240()
    {
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
        {
            Object_14100A240* pObject = p;
            pObject->pVtbl[0](pObject, 0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pObject, 0);
            else
                sub_0000000140771F10(pObject, 0);
        }
    }
};

struct Index_14100A240
{
    int nIndex;

    Index_14100A240(int n) : nIndex(n) {}
    Index_14100A240(const Index_14100A240& t) : nIndex(t.nIndex) {}
};

// A reference with the index it was stored at.
struct Entry_14100A240
{
    Ref_14100A240 tRef;                     // 0x00
    int nIndex;                             // 0x08

    Entry_14100A240(const Ref_14100A240& t, int n) : tRef(t), nIndex(n) {}
};

// A hash table of entries.
struct Map_14100A240
{
    void* pSlots;                           // 0x00
    unsigned int nCapacity;                 // 0x08
    unsigned int nCount;                    // 0x0C

    bool sub_000000014100A580(unsigned int nCapacity);
    void sub_000000014100A4A0(Index_14100A240* pIndex, const Entry_14100A240* pEntry);

    __forceinline int Insert(Index_14100A240* pSlot, const Entry_14100A240& tEntry)
    {
        if (tEntry.nIndex < 0)
            return g_0000000141C48F60;
        if (nCount * 2 + 1 > nCapacity)
        {
            unsigned int nNew = nCapacity * 2;
            if (!sub_000000014100A580(nNew >= 0x20 ? nNew : 0x20))
                return g_0000000141C48F60;
        }
        sub_000000014100A4A0(pSlot, &tEntry);
        return pSlot->nIndex;
    }
};
// 0x000000014100A580 bool Map_14100A240::sub_000000014100A580(unsigned int)
// 0x000000014100A4A0 void Map_14100A240::sub_000000014100A4A0(Index_14100A240*, const Entry_14100A240*)

// A list of counted references with a table from reference to index.
struct List_14100A240
{
    typedef Ref_14100A240 Element;

    Element* pData;                         // 0x00
    unsigned int nSize;                     // 0x08
    unsigned int nCapacity;                 // 0x0C
    Map_14100A240 tMap;                     // 0x10

    __forceinline Index_14100A240 Append(const Element& tValue)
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
                    return g_0000000141C48F60;
            }
            if (!sub_0000000140775090((Array_140775090*)this, nGrow))
                return g_0000000141C48F60;
        }
        nSize = nIndex + 1;
        void* pSlot = &pData[nIndex];
        if (pSlot)
            new (pSlot) Element(tValue);
        return nIndex;
    }

    Index_14100A240 sub_000000014100A240(const Ref_14100A240& tRef);
};

// Appends the reference and records its index in the table; returns the index, or the one that means none.
// 0x000000014100A240
Index_14100A240 List_14100A240::sub_000000014100A240(const Ref_14100A240& tRef)
{
    Index_14100A240 tSlot(0);
    Index_14100A240 tIndex = Append(tRef);
    int nResult = tIndex.nIndex != g_0000000141C48F60 ? tMap.Insert(&tSlot, Entry_14100A240(tRef, tIndex.nIndex)) : g_0000000141C48F60;
    bool bOk = nResult != g_0000000141C48F60;
    if (bOk)
        return tIndex;
    return g_0000000141C48F60;
}
