// 0x0000000140918DC0: blz::vector<Entry>::reserve: an Entry is a 64-bit key and a vector of 0x50-byte elements; the
// capacity's top bit marks storage the vector does not own. Grows by half (at least to the request), moves every
// entry into the new block, destroys and frees the old ones.
struct IAllocator_141D0CEA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
// the container allocator object (its vtable pointer), whose class this unit does not know
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0
static __forceinline IAllocator_141D0CEA0* Allocator_140918DC0() { return reinterpret_cast<IAllocator_141D0CEA0*>(&g_0000000141D0CEA0); }

struct Element_1408F5B10;
void sub_00000001408F5B10(Element_1408F5B10* pFirst, Element_1408F5B10* pLast);   // 0x00000001408F5B10

struct Element_140918DC0
{
    char aData[0x50];
};

struct Inner_140918DC0
{
    Element_140918DC0* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10, top bit set: not owned

    void MoveFrom(Inner_140918DC0& tOther);   // 0x00000001409191F0
    Inner_140918DC0(Inner_140918DC0&& tOther) : pData(nullptr), nSize(0), nCapacity(0) { MoveFrom(tOther); }
    ~Inner_140918DC0()
    {
        sub_00000001408F5B10(reinterpret_cast<Element_1408F5B10*>(pData), reinterpret_cast<Element_1408F5B10*>(pData + nSize));
        if (nCapacity >= 0)
        {
            if (pData)
                Allocator_140918DC0()->Free(pData);
            pData = nullptr;
        }
    }
};

struct Entry_140918DC0
{
    unsigned long long nKey;                // 0x00
    Inner_140918DC0 tValue;                 // 0x08

    Entry_140918DC0(Entry_140918DC0&& tOther) : nKey(tOther.nKey), tValue(static_cast<Inner_140918DC0&&>(tOther.tValue)) {}
};

#include <new>

struct Vector_140918DC0
{
    Entry_140918DC0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10, top bit set: not owned

    void reserve(unsigned long long nRequested);
};

// 0x0000000140918DC0
void Vector_140918DC0::reserve(unsigned long long nRequested)
{
    const unsigned long long nMask = 0x7FFFFFFFFFFFFFFFull;
    unsigned long long nOld = nCapacity & nMask;
    if (nRequested <= nOld)
        return;
    unsigned long long nNew = nOld + ((nCapacity >> 1) & 0x3FFFFFFFFFFFFFFFull);
    if (nNew < nRequested)
        nNew = nRequested;
    nCapacity = ((nCapacity ^ nNew) & nMask) ^ nCapacity;
    unsigned long long nBytes = nNew * sizeof(Entry_140918DC0);
    Entry_140918DC0* pNew = !nBytes ? nullptr : static_cast<Entry_140918DC0*>(Allocator_140918DC0()->Alloc(nBytes, 8));
    Entry_140918DC0* pDest = pNew;
    for (Entry_140918DC0 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pDest, ++p)
        new (pDest) Entry_140918DC0(static_cast<Entry_140918DC0&&>(*p));
    for (Entry_140918DC0 *pEnd = pData + nSize, *p = pData; p != pEnd; ++p)
        p->~Entry_140918DC0();
    if ((long long)nCapacity >= 0 && pData)
        Allocator_140918DC0()->Free(pData);
    pData = pNew;
    nCapacity &= nMask;
}
