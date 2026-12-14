// 0x00000001408AEC40  reserves 0x400 entries in a manager's lookup table and its vector of 0xB98-byte records.

struct IAllocator_1408AEC40
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_1408AEC40* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408AEC40
{
    char aData[0xB98];
};

struct Vector_1408AEC40
{
    Element_1408AEC40* pBegin;      // 0x00
    Element_1408AEC40* pEnd;        // 0x08
    Element_1408AEC40* pCapacity;   // 0x10
};

struct Owner_1408AEC40
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408AEC40 tVector;       // 0x38
};

struct MoveTag_1408AEC40 {};

Owner_1408AEC40* sub_000000014070F680();   // 0x000000014070F680
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
void sub_00000001407109F0(MoveTag_1408AEC40 tTag, Element_1408AEC40* pFirst, Element_1408AEC40* pLast, Element_1408AEC40* pDest);   // 0x00000001407109F0
void sub_0000000140710950(Vector_1408AEC40* pVector, Element_1408AEC40* pNew, long long nSize, long long nCapacity);   // 0x0000000140710950

// 0x00000001408AEC40
void sub_00000001408AEC40()
{
    Owner_1408AEC40* pOwner = sub_000000014070F680();
    sub_00000001405A2EB0(pOwner->aTable, 0x400);
    Vector_1408AEC40* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408AEC40* pAllocator = sub_00000001406DC3E0();
        Element_1408AEC40* pNew = (Element_1408AEC40*)pAllocator->Allocate(0x400 * sizeof(Element_1408AEC40), 8);
        sub_00000001407109F0(MoveTag_1408AEC40(), pVector->pBegin, pVector->pEnd, pNew);
        sub_0000000140710950(pVector, pNew, nSize, 0x400);
    }
}
