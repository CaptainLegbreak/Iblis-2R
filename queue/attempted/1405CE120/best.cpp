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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Vector_1405C9A30
{
    void* pData;            // 0x00
    long long nSize;        // 0x08
    long long nCapacity;    // 0x10, top bit set when the buffer is not owned
};
void sub_00000001405C9AC0(Vector_1405C9A30* pDst, Vector_1405C9A30* pSrc);   // 0x00000001405C9AC0

struct Entry_1405CE120
{
    unsigned char aData[0xA4];
};

struct Record_1405CE120
{
    unsigned char nType;    // 0x00
    int n04;                // 0x04
    int n08;                // 0x08
    int n0C;                // 0x0C
    int n10;                // 0x10
    Vector_1405C9A30 tList; // 0x18
    Entry_1405CE120 aInline[8];   // 0x30

    Record_1405CE120(const Record_1405CE120& tOther)
        : nType(tOther.nType), n04(tOther.n04), n08(tOther.n08), n0C(tOther.n0C), n10(tOther.n10)
    {
        tList.nSize = 0;
        tList.pData = aInline;
        tList.nCapacity = (long long)0x8000000000000008ull;
        sub_00000001405C9AC0(&tList, (Vector_1405C9A30*)&tOther.tList);
    }
};

struct Element_1405CCAD0;
void sub_00000001405CCAD0(Element_1405CCAD0* pFirst, Element_1405CCAD0* pLast);   // 0x00000001405CCAD0

struct Backout_1405CE120
{
    Record_1405CE120* pFirst;
    Record_1405CE120* pLast;

    ~Backout_1405CE120() { sub_00000001405CCAD0((Element_1405CCAD0*)pFirst, (Element_1405CCAD0*)pLast); }
    Record_1405CE120* Release() { pFirst = pLast; return pLast; }
};

// 0x00000001405CE120
Record_1405CE120* sub_00000001405CE120(void* pAllocator, Record_1405CE120* pFirst_p, Record_1405CE120* pLast, Record_1405CE120* pDest_p)
{
    Record_1405CE120* pFirst = pFirst_p;
    Record_1405CE120* pDest = pDest_p;
    for (; pFirst != pLast; ++pFirst, ++pDest)
        new (pDest) Record_1405CE120(*pFirst);
    sub_00000001405CCAD0((Element_1405CCAD0*)pDest, (Element_1405CCAD0*)pDest);
    return pDest;
}
