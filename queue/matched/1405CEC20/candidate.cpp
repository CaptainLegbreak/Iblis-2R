#include "D2R/Allocator.h"

struct Storage_1405D0330;
void* sub_00000001405D0330(int nOp, Storage_1405D0330* pSrc, void* pDst);   // 0x00000001405D0330
struct Storage_1405D0410;
void* sub_00000001405D0410(int nOp, Storage_1405D0410* pSrc, void* pDst);   // 0x00000001405D0410
struct Value_1405CEC20
{
    unsigned long long aData[12];   // 0x00
};
int sub_00000001405C8AC0();   // 0x00000001405C8AC0

struct Name_1405CEC20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405CEC20() : pData(nullptr), nSize(0) {}
};
struct Info_1405CEC20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405CEC20 tName;                        // 0x08

    Info_1405CEC20(int nSignature, int nType, Name_1405CEC20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405CEC20
{
    void* pfManager;                        // 0x00
    Value_1405CEC20* pValue;                          // 0x08
};

// The manager of a 0x60-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405CEC20
void* sub_00000001405CEC20(int nOp, HeapStorage_1405CEC20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        static_cast<HeapStorage_1405CEC20*>(pDst)->pValue = pMemory ? new (pMemory) Value_1405CEC20(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405CEC20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D0330 : (void*)&sub_00000001405D0410;
    case 1:
        static_cast<HeapStorage_1405CEC20*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1405CEC20* pValue = pSrc->pValue;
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

        *static_cast<Info_1405CEC20*>(pDst) = Info_1405CEC20(sub_00000001405C8AC0(), sub_00000001405C8AC0(), Name_1405CEC20());
        return nullptr;
    }
    }
    return nullptr;
}
