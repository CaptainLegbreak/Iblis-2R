#include "D2R/Allocator.h"

struct Storage_1405D15F0;
void* sub_00000001405D15F0(int nOp, Storage_1405D15F0* pSrc, void* pDst);   // 0x00000001405D15F0
struct Storage_1405D16D0;
void* sub_00000001405D16D0(int nOp, Storage_1405D16D0* pSrc, void* pDst);   // 0x00000001405D16D0
struct Value_1405CF8A0
{
    unsigned long long aData[1];   // 0x00
};
int sub_000000014052B400();   // 0x000000014052B400

struct Name_1405CF8A0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CF8A0() : pData(nullptr), nSize(0) {}
};
struct Info_1405CF8A0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CF8A0 tName;                        // 0x08

    Info_1405CF8A0(int nSignature, int nType, Name_1405CF8A0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405CF8A0
{
    void* pfManager;                        // 0x00
    Value_1405CF8A0* pValue;                          // 0x08
};

// The manager of a 0x8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405CF8A0
void* sub_00000001405CF8A0(int nOp, HeapStorage_1405CF8A0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x8, 16);
        static_cast<HeapStorage_1405CF8A0*>(pDst)->pValue = pMemory ? new (pMemory) Value_1405CF8A0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405CF8A0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D15F0 : (void*)&sub_00000001405D16D0;
    case 1:
        static_cast<HeapStorage_1405CF8A0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1405CF8A0* pValue = pSrc->pValue;
        if (pValue)
            GetAllocator()->Free(pValue);
        return nullptr;
    }
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1405CF8A0*>(pDst) = Info_1405CF8A0(sub_000000014052B400(), sub_000000014052B400(), Name_1405CF8A0());
        return nullptr;
    }
    }
    return nullptr;
}
