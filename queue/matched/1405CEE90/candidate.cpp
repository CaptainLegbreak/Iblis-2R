#include "D2R/Allocator.h"

struct Storage_1405D05C0;
void* sub_00000001405D05C0(int nOp, Storage_1405D05C0* pSrc, void* pDst);   // 0x00000001405D05C0
struct Storage_1405D06A0;
void* sub_00000001405D06A0(int nOp, Storage_1405D06A0* pSrc, void* pDst);   // 0x00000001405D06A0
struct Value_1405CEE90
{
    unsigned long long aData[5];   // 0x00
};
int sub_00000001405C8B20();   // 0x00000001405C8B20

struct Name_1405CEE90
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CEE90() : pData(nullptr), nSize(0) {}
};
struct Info_1405CEE90
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CEE90 tName;                        // 0x08

    Info_1405CEE90(int nSignature, int nType, Name_1405CEE90 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405CEE90
{
    void* pfManager;                        // 0x00
    Value_1405CEE90* pValue;                          // 0x08
};

// The manager of a 0x28-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405CEE90
void* sub_00000001405CEE90(int nOp, HeapStorage_1405CEE90* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x28, 16);
        static_cast<HeapStorage_1405CEE90*>(pDst)->pValue = pMemory ? new (pMemory) Value_1405CEE90(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405CEE90*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D05C0 : (void*)&sub_00000001405D06A0;
    case 1:
        static_cast<HeapStorage_1405CEE90*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1405CEE90* pValue = pSrc->pValue;
        IAllocator* pAllocator = GetAllocator();
        if (pValue)
            pAllocator->Free(pValue);
        return nullptr;
    }
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1405CEE90*>(pDst) = Info_1405CEE90(sub_00000001405C8B20(), sub_00000001405C8B20(), Name_1405CEE90());
        return nullptr;
    }
    }
    return nullptr;
}
