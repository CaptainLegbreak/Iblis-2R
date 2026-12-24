#include "D2R/Allocator.h"

struct Storage_14085A540;
void* sub_000000014085A540(int nOp, Storage_14085A540* pSrc, void* pDst);   // 0x000000014085A540
struct Storage_14085A620;
void* sub_000000014085A620(int nOp, Storage_14085A620* pSrc, void* pDst);   // 0x000000014085A620
struct Value_1408576E0
{
    unsigned int aData[11];   // 0x00
};
int sub_0000000140844240();   // 0x0000000140844240

struct Name_1408576E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408576E0() : pData(nullptr), nSize(0) {}
};
struct Info_1408576E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408576E0 tName;                        // 0x08

    Info_1408576E0(int nSignature, int nType, Name_1408576E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408576E0
{
    void* pfManager;                        // 0x00
    Value_1408576E0* pValue;                          // 0x08
};

// The manager of a 0x2C-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408576E0
void* sub_00000001408576E0(int nOp, HeapStorage_1408576E0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x2C, 16);
        static_cast<HeapStorage_1408576E0*>(pDst)->pValue = pMemory ? new (pMemory) Value_1408576E0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408576E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A540 : (void*)&sub_000000014085A620;
    case 1:
        static_cast<HeapStorage_1408576E0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1408576E0* pValue = pSrc->pValue;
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

        *static_cast<Info_1408576E0*>(pDst) = Info_1408576E0(sub_0000000140844240(), sub_0000000140844240(), Name_1408576E0());
        return nullptr;
    }
    }
    return nullptr;
}
