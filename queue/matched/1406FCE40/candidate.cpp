#include "D2R/Allocator.h"

struct Storage_1406FF6A0;
void* sub_00000001406FF6A0(int nOp, Storage_1406FF6A0* pSrc, void* pDst);   // 0x00000001406FF6A0
struct Storage_1406FF780;
void* sub_00000001406FF780(int nOp, Storage_1406FF780* pSrc, void* pDst);   // 0x00000001406FF780
struct Value_1406FCE40
{
    unsigned int aData[11];   // 0x00
};
int sub_00000001406F5800();   // 0x00000001406F5800

struct Name_1406FCE40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FCE40() : pData(nullptr), nSize(0) {}
};
struct Info_1406FCE40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FCE40 tName;                        // 0x08

    Info_1406FCE40(int nSignature, int nType, Name_1406FCE40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1406FCE40
{
    void* pfManager;                        // 0x00
    Value_1406FCE40* pValue;                          // 0x08
};

// The manager of a 0x2C-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001406FCE40
void* sub_00000001406FCE40(int nOp, HeapStorage_1406FCE40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x2C, 16);
        static_cast<HeapStorage_1406FCE40*>(pDst)->pValue = pMemory ? new (pMemory) Value_1406FCE40(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1406FCE40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001406FF6A0 : (void*)&sub_00000001406FF780;
    case 1:
        static_cast<HeapStorage_1406FCE40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1406FCE40* pValue = pSrc->pValue;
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

        *static_cast<Info_1406FCE40*>(pDst) = Info_1406FCE40(sub_00000001406F5800(), sub_00000001406F5800(), Name_1406FCE40());
        return nullptr;
    }
    }
    return nullptr;
}
