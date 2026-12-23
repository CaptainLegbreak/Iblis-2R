// std::_Uninitialized_copy for 0x550-byte records: copy-constructs [pFirst, pLast) at pDest (the plain fields, then
#include <new>
// the list with its 8-entry inline buffer), with the backout guard that would destroy what was built.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Vector_1406393A0
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};
void sub_0000000140639430(Vector_1406393A0* pDst, Vector_1406393A0* pSrc);   // 0x0000000140639430

struct Entry_14063DA90
{
    unsigned char aData[0xA4];
};

struct Record_14063DA90
{
    unsigned char nType;    // 0x00
    int n04;                // 0x04
    int n08;                // 0x08
    int n0C;                // 0x0C
    int n10;                // 0x10
    Vector_1406393A0 tList; // 0x18
    Entry_14063DA90 aInline[8];   // 0x30

    Record_14063DA90(const Record_14063DA90& tOther)
        : nType(tOther.nType), n04(tOther.n04), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10)
    {
        tList.nSize = 0;
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000008ull;
        sub_0000000140639430(&tList, (Vector_1406393A0*)&tOther.tList);
    }
};

struct Element_14063C440;
void sub_000000014063C440(Element_14063C440* pFirst, Element_14063C440* pLast);   // 0x000000014063C440

struct Backout_14063DA90
{
    Record_14063DA90* pFirst;
    Record_14063DA90* pLast;

    ~Backout_14063DA90() { sub_000000014063C440((Element_14063C440*)pFirst, (Element_14063C440*)pLast); }
    Record_14063DA90* Release() { pFirst = pLast; return pLast; }
};

// 0x000000014063DA90
Record_14063DA90* sub_000000014063DA90(void* pAllocator, Record_14063DA90* pFirst_p, Record_14063DA90* pLast, Record_14063DA90* pDest_p)
{
    Record_14063DA90* pFirst = pFirst_p;
    Record_14063DA90* pDest = pDest_p;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Record_14063DA90(*pFirst);
    sub_000000014063C440((Element_14063C440*)pDest, (Element_14063C440*)pDest);
    return pDest;
}
