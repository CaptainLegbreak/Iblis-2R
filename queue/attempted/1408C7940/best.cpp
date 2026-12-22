#include "D2R/Allocator.h"

struct Storage_1408CA590;
void* sub_00000001408CA590(int nOp, Storage_1408CA590* pSrc, void* pDst);   // 0x00000001408CA590
struct Storage_1408CA670;
void* sub_00000001408CA670(int nOp, Storage_1408CA670* pSrc, void* pDst);   // 0x00000001408CA670
struct Value_1408C7940;
Value_1408C7940* sub_00000001408C59C0(Value_1408C7940* pThis, const Value_1408C7940* pOther);   // 0x00000001408C59C0
int sub_00000001408B5460();   // 0x00000001408B5460

struct Name_1408C7940
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C7940() : pData(nullptr), nSize(0) {}
};
struct Info_1408C7940
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C7940 tName;                        // 0x08

    Info_1408C7940(int nSignature, int nType, Name_1408C7940 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C7940
{
    void* pfManager;                        // 0x00
    Value_1408C7940* pValue;                          // 0x08
};

// The manager of a 0x170-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C7940
void* sub_00000001408C7940(int nOp, HeapStorage_1408C7940* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x170, 16);
        static_cast<HeapStorage_1408C7940*>(pDst)->pValue = pMemory ? sub_00000001408C59C0(static_cast<Value_1408C7940*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C7940*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA590 : (void*)&sub_00000001408CA670;
    case 1:
        static_cast<HeapStorage_1408C7940*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1408C7940* pValue = pSrc->pValue;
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

        *static_cast<Info_1408C7940*>(pDst) = Info_1408C7940(sub_00000001408B5460(), sub_00000001408B5460(), Name_1408C7940());
        return nullptr;
    }
    }
    return nullptr;
}
