#include "D2R/Allocator.h"

struct Storage_1408595A0;
void* sub_00000001408595A0(int nOp, Storage_1408595A0* pSrc, void* pDst);   // 0x00000001408595A0
struct Storage_140859680;
void* sub_0000000140859680(int nOp, Storage_140859680* pSrc, void* pDst);   // 0x0000000140859680
struct Pair_140856900
{
    float x, y;
};
struct Item_140856900
{
    unsigned long long aData[2];            // 0x00
};
// An optional 16-byte item: its flag says whether the item is there; destroying it clears the flag.
struct OptionalItem_140856900
{
    Item_140856900 tItem;                   // 0x00
    bool bHasItem;                          // 0x10

    OptionalItem_140856900(const OptionalItem_140856900& o)
    {
        bHasItem = o.bHasItem;
        if (bHasItem)
            tItem = o.tItem;
    }
    ~OptionalItem_140856900() { bHasItem = false; }
};
struct Value_140856900
{
    int nFirst;                             // 0x00
    Pair_140856900 tPair;                   // 0x04
    int nLast;                              // 0x0C
    OptionalItem_140856900 tItem;           // 0x10
};
int sub_00000001404CEC00();   // 0x00000001404CEC00

struct Name_140856900
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856900() : pData(nullptr), nSize(0) {}
};
struct Info_140856900
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856900 tName;                        // 0x08

    Info_140856900(int nSignature, int nType, Name_140856900 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140856900
{
    void* pfManager;                        // 0x00
    Value_140856900* pValue;                // 0x08
};

// The manager of a 0x30-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140856900
void* sub_0000000140856900(int nOp, HeapStorage_140856900* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x30, 16);
        static_cast<HeapStorage_140856900*>(pDst)->pValue = pMemory ? new (pMemory) Value_140856900(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140856900*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408595A0 : (void*)&sub_0000000140859680;
    case 1:
        static_cast<HeapStorage_140856900*>(pDst)->pValue = pSrc->pValue;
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

        *static_cast<Info_140856900*>(pDst) = Info_140856900(sub_00000001404CEC00(), sub_00000001404CEC00(), Name_140856900());
        return nullptr;
    }
    }
    return nullptr;
}
