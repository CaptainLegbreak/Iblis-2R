#include <new>

struct Entry_405975B0
{
    char aData[0xD0];
};

struct EntryArray_1405D1380;
void sub_000000014057F5E0(EntryArray_1405D1380* pThis, EntryArray_1405D1380* pOther);   // 0x000000014057F5E0

struct EntryArray_1405D1380
{
    Entry_405975B0* pData;          // 0x00
    unsigned long long nCount;      // 0x08
    long long nHandle;              // 0x10
    Entry_405975B0 aInline[8];      // 0x18

    EntryArray_1405D1380(EntryArray_1405D1380&& tOther) : pData(aInline), nCount(0), nHandle(0x8000000000000008LL)
    {
        sub_000000014057F5E0(this, &tOther);
    }
};

struct Element_1405974B0;
void sub_00000001405974B0(Element_1405974B0* pFirst, Element_1405974B0* pLast);   // 0x00000001405974B0

struct Element_1405D1380
{
    EntryArray_1405D1380 tEntries;  // 0x000
    void* pObject;                  // 0x698

    Element_1405D1380(Element_1405D1380&& tOther) : tEntries(static_cast<EntryArray_1405D1380&&>(tOther.tEntries)), pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};
static_assert(sizeof(Element_1405D1380) == 0x6A0, "size");

struct Backout_1405D1380
{
    Element_1405D1380* pFirst;
    Element_1405D1380* pLast;

    ~Backout_1405D1380() { sub_00000001405974B0(reinterpret_cast<Element_1405974B0*>(pFirst), reinterpret_cast<Element_1405974B0*>(pLast)); }
    Element_1405D1380* Release() { pFirst = pLast; return pLast; }
};

// Move-constructs [pFirst, pLast) into the uninitialised storage at pDest and returns the end of the new range.
inline Element_1405D1380* Impl_1405D1380(void* pAllocator, Element_1405D1380* pFirst, Element_1405D1380* pLast, Element_1405D1380* pDest)
{
    Backout_1405D1380 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
    {
        new (tBackout.pLast) Element_1405D1380(static_cast<Element_1405D1380&&>(*pFirst));
        ++tBackout.pLast;
    }
    return tBackout.Release();
}

// 0x00000001405D1380
Element_1405D1380* sub_00000001405D1380(void* pAllocator, Element_1405D1380* pFirst, Element_1405D1380* pLast, Element_1405D1380* pDest)
{
    return Impl_1405D1380(pAllocator, pFirst, pLast, pDest);
}
