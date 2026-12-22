// 0x00000001408AE990  reserves 0x400 entries in a manager's lookup table and its vector of records.

struct IAllocator_1408AE990;
typedef void* (*AllocateFn_1408AE990)(IAllocator_1408AE990* pThis, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_1408AE990
{
    void* pSlot0;
    AllocateFn_1408AE990 pfnAllocate;       // 0x08
};
struct IAllocator_1408AE990
{
    const AllocatorVtbl_1408AE990* pVtbl;
};
IAllocator_1408AE990* sub_00000001406DC3E0();   // 0x00000001406DC3E0

struct Element_1408AE990
{
    char aData[0xC0];
};

struct Vector_1408AE990
{
    Element_1408AE990* pBegin;      // 0x00
    Element_1408AE990* pEnd;        // 0x08
    Element_1408AE990* pCapacity;   // 0x10
};

struct Owner_1408AE990
{
    char pad0x00[0x20];
    char aTable[0x18];              // 0x20
    Vector_1408AE990 tVector;       // 0x38
};

Owner_1408AE990* sub_0000000140836140();   // 0x0000000140836140
void sub_00000001405A2EB0(void* pTable, int nCount);   // 0x00000001405A2EB0
void sub_0000000140839ED0(void* pUnused, Element_1408AE990* pFirst, Element_1408AE990* pLast, Element_1408AE990* pDest);   // 0x0000000140839ED0
void sub_0000000140839E00(Vector_1408AE990* pVector, Element_1408AE990* pNew, long long nSize, long long nCapacity);   // 0x0000000140839E00

// 0x00000001408AE990
void sub_00000001408AE990()
{
    Owner_1408AE990* pOwner = sub_0000000140836140();
    sub_00000001405A2EB0(pOwner->aTable, 0x400);
    Vector_1408AE990* pVector = &pOwner->tVector;
    if ((unsigned long long)(pVector->pCapacity - pVector->pBegin) < 0x400)
    {
        long long nSize = pVector->pEnd - pVector->pBegin;
        IAllocator_1408AE990* pAllocator = sub_00000001406DC3E0();
        AllocateFn_1408AE990 pfnAllocate = pAllocator->pVtbl->pfnAllocate;
        Element_1408AE990* pNew = (Element_1408AE990*)pfnAllocate(pAllocator, 0x400 * sizeof(Element_1408AE990), 8);
        sub_0000000140839ED0(nullptr, pVector->pBegin, pVector->pEnd, pNew);
        sub_0000000140839E00(pVector, pNew, nSize, 0x400);
    }
}
