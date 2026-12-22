#include "D2R/Allocator.h"

struct Storage_1405D26B0;
void* sub_00000001405D26B0(int nOp, Storage_1405D26B0* pSrc, void* pDst);   // 0x00000001405D26B0
struct Storage_1405D2790;
void* sub_00000001405D2790(int nOp, Storage_1405D2790* pSrc, void* pDst);   // 0x00000001405D2790
struct Record_57D790;
Record_57D790* sub_000000014057D790(Record_57D790* pThis, const Record_57D790* pOther);   // 0x000000014057D790
int sub_000000014059B090();   // 0x000000014059B090

struct Name_1405C7650
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7650() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7650
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7650 tName;                        // 0x08

    Info_1405C7650(int nSignature, int nType, Name_1405C7650 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405C7650
{
    void* pfManager;                        // 0x00
    Record_57D790* pValue;                          // 0x08
};

// The manager of a 0xD8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405C7650
void* sub_00000001405C7650(int nOp, HeapStorage_1405C7650* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xD8, 16);
        static_cast<HeapStorage_1405C7650*>(pDst)->pValue = pMemory ? sub_000000014057D790(static_cast<Record_57D790*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405C7650*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D26B0 : (void*)&sub_00000001405D2790;
    case 1:
        static_cast<HeapStorage_1405C7650*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_57D790* pValue = pSrc->pValue;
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

        *static_cast<Info_1405C7650*>(pDst) = Info_1405C7650(sub_000000014059B090(), sub_000000014059B090(), Name_1405C7650());
        return nullptr;
    }
    }
    return nullptr;
}
