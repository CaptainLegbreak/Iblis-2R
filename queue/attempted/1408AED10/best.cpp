// 0x00000001408AED10  reserves 0x400 entries in a manager's lookup table and its vector of 0xC0-byte records.

struct IAllocator_1408AED10
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_1408AED10* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408AED10
{
    char aData[0xC0];
};

struct Vector_1408AED10
{
    Element_1408AED10* pBegin;      // 0x00
    Element_1408AED10* pEnd;        // 0x08
    Element_1408AED10* pCapacity;   // 0x10
};

struct Owner_1408AED10
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408AED10 tVector;       // 0x38
};

struct MoveTag_1408AED10 {};

Owner_1408AED10* sub_0000000140592A40();   // 0x0000000140592A40
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
void sub_00000001408B7CD0(MoveTag_1408AED10 tTag, Element_1408AED10* pFirst, Element_1408AED10* pLast, Element_1408AED10* pDest);   // 0x00000001408B7CD0
void sub_0000000140839E00(Vector_1408AED10* pVector, Element_1408AED10* pNew, long long nSize, long long nCapacity);   // 0x0000000140839E00

// 0x00000001408AED10
void sub_00000001408AED10()
{
    Owner_1408AED10* pOwner = sub_0000000140592A40();
    sub_00000001405A2EB0(pOwner->aTable, 0x400);
    Vector_1408AED10* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408AED10* pAllocator = sub_00000001406DC3E0();
        Element_1408AED10* pNew = (Element_1408AED10*)pAllocator->Allocate(0x400 * sizeof(Element_1408AED10), 8);
        sub_00000001408B7CD0(MoveTag_1408AED10(), pVector->pBegin, pVector->pEnd, pNew);
        sub_0000000140839E00(pVector, pNew, nSize, 0x400);
    }
}
