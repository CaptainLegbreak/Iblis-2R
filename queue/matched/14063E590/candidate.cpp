#include "D2R/Allocator.h"

struct Storage_14063FCA0;
void* sub_000000014063FCA0(int nOp, Storage_14063FCA0* pSrc, void* pDst);   // 0x000000014063FCA0
struct Storage_14063FD80;
void* sub_000000014063FD80(int nOp, Storage_14063FD80* pSrc, void* pDst);   // 0x000000014063FD80
struct Value_14063E590
{
    unsigned long long aData[12];   // 0x00
};
int sub_0000000140638430();   // 0x0000000140638430

struct Name_14063E590
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063E590() : pData(nullptr), nSize(0) {}
};
struct Info_14063E590
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063E590 tName;                        // 0x08

    Info_14063E590(int nSignature, int nType, Name_14063E590 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14063E590
{
    void* pfManager;                        // 0x00
    Value_14063E590* pValue;                          // 0x08
};

// The manager of a 0x60-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014063E590
void* sub_000000014063E590(int nOp, HeapStorage_14063E590* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        static_cast<HeapStorage_14063E590*>(pDst)->pValue = pMemory ? new (pMemory) Value_14063E590(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14063E590*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014063FCA0 : (void*)&sub_000000014063FD80;
    case 1:
        static_cast<HeapStorage_14063E590*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14063E590* pValue = pSrc->pValue;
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

        *static_cast<Info_14063E590*>(pDst) = Info_14063E590(sub_0000000140638430(), sub_0000000140638430(), Name_14063E590());
        return nullptr;
    }
    }
    return nullptr;
}
