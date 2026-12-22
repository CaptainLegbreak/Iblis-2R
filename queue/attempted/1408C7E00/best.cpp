#include "D2R/Allocator.h"

struct Storage_1408CAAA0;
void* sub_00000001408CAAA0(int nOp, Storage_1408CAAA0* pSrc, void* pDst);   // 0x00000001408CAAA0
struct Storage_1408CAB80;
void* sub_00000001408CAB80(int nOp, Storage_1408CAB80* pSrc, void* pDst);   // 0x00000001408CAB80
struct Pair_1408C7E00
{
    float x, y;
};
struct Item_1408C7E00
{
    unsigned long long aData[2];            // 0x00
};
// An optional 16-byte item: its flag says whether the item is there; destroying it clears the flag.
struct OptionalItem_1408C7E00
{
    Item_1408C7E00 tItem;                   // 0x00
    bool bHasItem;                          // 0x10

    OptionalItem_1408C7E00(const OptionalItem_1408C7E00& o)
    {
        bHasItem = o.bHasItem;
        if (bHasItem)
            tItem = o.tItem;
    }
    ~OptionalItem_1408C7E00() { bHasItem = false; }
};
struct Value_1408C7E00
{
    int nFirst;                             // 0x00
    Pair_1408C7E00 tPair;                   // 0x04
    int nLast;                              // 0x0C
    OptionalItem_1408C7E00 tItem;           // 0x10
};
int sub_000000014053D4A0();   // 0x000000014053D4A0

struct Name_1408C7E00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C7E00() : pData(nullptr), nSize(0) {}
};
struct Info_1408C7E00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C7E00 tName;                        // 0x08

    Info_1408C7E00(int nSignature, int nType, Name_1408C7E00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C7E00
{
    void* pfManager;                        // 0x00
    Value_1408C7E00* pValue;                // 0x08
};

// The manager of a 0x30-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C7E00
void* sub_00000001408C7E00(int nOp, HeapStorage_1408C7E00* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x30, 16);
        static_cast<HeapStorage_1408C7E00*>(pDst)->pValue = pMemory ? new (pMemory) Value_1408C7E00(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C7E00*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CAAA0 : (void*)&sub_00000001408CAB80;
    case 1:
        static_cast<HeapStorage_1408C7E00*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
        delete pSrc->pValue;
        return nullptr;
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1408C7E00*>(pDst) = Info_1408C7E00(sub_000000014053D4A0(), sub_000000014053D4A0(), Name_1408C7E00());
        return nullptr;
    }
    }
    return nullptr;
}
