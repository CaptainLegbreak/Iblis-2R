// 0x00000001408AEB70  reserves 0x400 entries in a manager's lookup table and its vector of 0x128-byte records.

struct IAllocator_1408AEB70
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_1408AEB70* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408AEB70
{
    char aData[0x128];
};

struct Vector_1408AEB70
{
    Element_1408AEB70* pBegin;      // 0x00
    Element_1408AEB70* pEnd;        // 0x08
    Element_1408AEB70* pCapacity;   // 0x10
};

struct Owner_1408AEB70
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408AEB70 tVector;       // 0x38
};

struct MoveTag_1408AEB70 {};

Owner_1408AEB70* sub_00000001407059B0();   // 0x00000001407059B0
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
void sub_0000000140839C00(MoveTag_1408AEB70 tTag, Element_1408AEB70* pFirst, Element_1408AEB70* pLast, Element_1408AEB70* pDest);   // 0x0000000140839C00
void sub_0000000140839B70(Vector_1408AEB70* pVector, Element_1408AEB70* pNew, long long nSize, long long nCapacity);   // 0x0000000140839B70

// 0x00000001408AEB70
void sub_00000001408AEB70()
{
    Owner_1408AEB70* pOwner = sub_00000001407059B0();
    sub_00000001405A2EB0(pOwner->aTable, 0x400);
    Vector_1408AEB70* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408AEB70* pAllocator = sub_00000001406DC3E0();
        Element_1408AEB70* pNew = (Element_1408AEB70*)pAllocator->Allocate(0x400 * sizeof(Element_1408AEB70), 8);
        sub_0000000140839C00(MoveTag_1408AEB70(), pVector->pBegin, pVector->pEnd, pNew);
        sub_0000000140839B70(pVector, pNew, nSize, 0x400);
    }
}
