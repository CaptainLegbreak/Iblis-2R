#include "D2R/Allocator.h"

struct Storage_1408C6830;
void* sub_00000001408C6830(int nOp, Storage_1408C6830* pSrc, void* pDst);   // 0x00000001408C6830
struct Storage_1408C6940;
void* sub_00000001408C6940(int nOp, Storage_1408C6940* pSrc, void* pDst);   // 0x00000001408C6940
struct Value_1408C4A20;
Value_1408C4A20* sub_000000014005CDA0(Value_1408C4A20* pThis, const Value_1408C4A20* pOther);   // 0x000000014005CDA0
int sub_00000001408B5220();   // 0x00000001408B5220

struct Name_1408C4A20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C4A20() : pData(nullptr), nSize(0) {}
};
struct Info_1408C4A20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C4A20 tName;                        // 0x08

    Info_1408C4A20(int nSignature, int nType, Name_1408C4A20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C4A20
{
    void* pfManager;                        // 0x00
    Value_1408C4A20* pValue;                          // 0x08
};

// The manager of a 0x28-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C4A20
void* sub_00000001408C4A20(int nOp, HeapStorage_1408C4A20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x28, 16);
        static_cast<HeapStorage_1408C4A20*>(pDst)->pValue = pMemory ? sub_000000014005CDA0(static_cast<Value_1408C4A20*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C4A20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C6830 : (void*)&sub_00000001408C6940;
    case 1:
        static_cast<HeapStorage_1408C4A20*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1408C4A20* pValue = pSrc->pValue;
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

        *static_cast<Info_1408C4A20*>(pDst) = Info_1408C4A20(sub_00000001408B5220(), sub_00000001408B5220(), Name_1408C4A20());
        return nullptr;
    }
    }
    return nullptr;
}
