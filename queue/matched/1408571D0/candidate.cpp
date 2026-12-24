#include "D2R/Allocator.h"

struct Storage_140859F80;
void* sub_0000000140859F80(int nOp, Storage_140859F80* pSrc, void* pDst);   // 0x0000000140859F80
struct Storage_14085A060;
void* sub_000000014085A060(int nOp, Storage_14085A060* pSrc, void* pDst);   // 0x000000014085A060
struct Value_1408571D0
{
    unsigned long long aData[5];   // 0x00
};
int sub_0000000140844180();   // 0x0000000140844180

struct Name_1408571D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408571D0() : pData(nullptr), nSize(0) {}
};
struct Info_1408571D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408571D0 tName;                        // 0x08

    Info_1408571D0(int nSignature, int nType, Name_1408571D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408571D0
{
    void* pfManager;                        // 0x00
    Value_1408571D0* pValue;                          // 0x08
};

// The manager of a 0x28-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408571D0
void* sub_00000001408571D0(int nOp, HeapStorage_1408571D0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x28, 16);
        static_cast<HeapStorage_1408571D0*>(pDst)->pValue = pMemory ? new (pMemory) Value_1408571D0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408571D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859F80 : (void*)&sub_000000014085A060;
    case 1:
        static_cast<HeapStorage_1408571D0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1408571D0* pValue = pSrc->pValue;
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

        *static_cast<Info_1408571D0*>(pDst) = Info_1408571D0(sub_0000000140844180(), sub_0000000140844180(), Name_1408571D0());
        return nullptr;
    }
    }
    return nullptr;
}
