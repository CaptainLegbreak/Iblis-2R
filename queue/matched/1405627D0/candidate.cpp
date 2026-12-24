#include <new>

struct Entry_405975B0
{
    char aData[0xD0];
};

struct Array_140510BD0;
void sub_0000000140510BD0(Array_140510BD0* pThis, Array_140510BD0* pOther);   // 0x0000000140510BD0

struct Array_140510BD0
{
    Entry_405975B0* pData;          // 0x00
    unsigned long long nCount;      // 0x08
    long long nHandle;              // 0x10
    Entry_405975B0 aInline[8];      // 0x18

    Array_140510BD0(Array_140510BD0&& tOther) : pData(aInline), nCount(0), nHandle(0x8000000000000008LL)
    {
        sub_0000000140510BD0(this, &tOther);
    }
};

struct Element_140528B80;
void sub_0000000140528B80(Element_140528B80* pFirst, Element_140528B80* pLast);   // 0x0000000140528B80

struct Element_1405627D0
{
    Array_140510BD0 tEntries;  // 0x000
    void* pObject;                  // 0x698

    Element_1405627D0(Element_1405627D0&& tOther) : tEntries(static_cast<Array_140510BD0&&>(tOther.tEntries)), pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};
static_assert(sizeof(Element_1405627D0) == 0x6A0, "size");

struct Backout_1405627D0
{
    Element_1405627D0* pFirst;
    Element_1405627D0* pLast;

    ~Backout_1405627D0() { sub_0000000140528B80(reinterpret_cast<Element_140528B80*>(pFirst), reinterpret_cast<Element_140528B80*>(pLast)); }
    Element_1405627D0* Release() { pFirst = pLast; return pLast; }
};

// Move-constructs [pFirst, pLast) into the uninitialised storage at pDest and returns the end of the new range.
inline Element_1405627D0* Impl_1405627D0(void* pAllocator, Element_1405627D0* pFirst, Element_1405627D0* pLast, Element_1405627D0* pDest)
{
    Backout_1405627D0 tBackout = { pDest, pDest };
    for (; pFirst != pLast; ++pFirst)
    {
        new (tBackout.pLast) Element_1405627D0(static_cast<Element_1405627D0&&>(*pFirst));
        ++tBackout.pLast;
    }
    return tBackout.Release();
}

// 0x00000001405627D0
Element_1405627D0* sub_00000001405627D0(void* pAllocator, Element_1405627D0* pFirst, Element_1405627D0* pLast, Element_1405627D0* pDest)
{
    return Impl_1405627D0(pAllocator, pFirst, pLast, pDest);
}
