#include "D2R/Allocator.h"

struct Storage_14085A6F0;
void* sub_000000014085A6F0(int nOp, Storage_14085A6F0* pSrc, void* pDst);   // 0x000000014085A6F0
struct Storage_14085A7D0;
void* sub_000000014085A7D0(int nOp, Storage_14085A7D0* pSrc, void* pDst);   // 0x000000014085A7D0
struct Value_140857890
{
    unsigned int aData[27];   // 0x00
};
int sub_000000014054B2E0();   // 0x000000014054B2E0

struct Name_140857890
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140857890() : pData(nullptr), nSize(0) {}
};
struct Info_140857890
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140857890 tName;                        // 0x08

    Info_140857890(int nSignature, int nType, Name_140857890 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140857890
{
    void* pfManager;                        // 0x00
    Value_140857890* pValue;                          // 0x08
};

// The manager of a 0x6C-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140857890
void* sub_0000000140857890(int nOp, HeapStorage_140857890* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x6C, 16);
        static_cast<HeapStorage_140857890*>(pDst)->pValue = pMemory ? new (pMemory) Value_140857890(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140857890*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A6F0 : (void*)&sub_000000014085A7D0;
    case 1:
        static_cast<HeapStorage_140857890*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_140857890* pValue = pSrc->pValue;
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

        *static_cast<Info_140857890*>(pDst) = Info_140857890(sub_000000014054B2E0(), sub_000000014054B2E0(), Name_140857890());
        return nullptr;
    }
    }
    return nullptr;
}
