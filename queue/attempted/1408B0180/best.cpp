// 0x00000001408B0180  reserves 0x5000 entries in a manager's lookup table and its vector of 0x30-byte records.

struct IAllocator_1408B0180
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
};
IAllocator_1408B0180* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408B0180
{
    char aData[0x30];
};

struct Vector_1408B0180
{
    Element_1408B0180* pBegin;      // 0x00
    Element_1408B0180* pEnd;        // 0x08
    Element_1408B0180* pCapacity;   // 0x10
};

struct Owner_1408B0180
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408B0180 tVector;       // 0x38
};

struct MoveTag_1408B0180 {};

Owner_1408B0180* sub_00000001405A7E60();   // 0x00000001405A7E60
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
void sub_00000001408B7FF0(MoveTag_1408B0180 tTag, Element_1408B0180* pFirst, Element_1408B0180* pLast, Element_1408B0180* pDest);   // 0x00000001408B7FF0
void sub_00000001408B7F50(Vector_1408B0180* pVector, Element_1408B0180* pNew, long long nSize, long long nCapacity);   // 0x00000001408B7F50

// 0x00000001408B0180
void sub_00000001408B0180()
{
    Owner_1408B0180* pOwner = sub_00000001405A7E60();
    sub_00000001405A2EB0(pOwner->aTable, 0x5000);
    Vector_1408B0180* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x5000)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408B0180* pAllocator = sub_00000001406DC3E0();
        Element_1408B0180* pNew = (Element_1408B0180*)pAllocator->Allocate(0x5000 * sizeof(Element_1408B0180), 8);
        sub_00000001408B7FF0(MoveTag_1408B0180(), pVector->pBegin, pVector->pEnd, pNew);
        sub_00000001408B7F50(pVector, pNew, nSize, 0x5000);
    }
}
