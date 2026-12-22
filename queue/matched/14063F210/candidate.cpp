#include "D2R/Allocator.h"

struct Storage_140640F60;
void* sub_0000000140640F60(int nOp, Storage_140640F60* pSrc, void* pDst);   // 0x0000000140640F60
struct Storage_140641040;
void* sub_0000000140641040(int nOp, Storage_140641040* pSrc, void* pDst);   // 0x0000000140641040
struct Value_14063F210
{
    unsigned long long aData[1];   // 0x00
};
int sub_0000000140599D30();   // 0x0000000140599D30

struct Name_14063F210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14063F210() : pData(nullptr), nSize(0) {}
};
struct Info_14063F210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14063F210 tName;                        // 0x08

    Info_14063F210(int nSignature, int nType, Name_14063F210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14063F210
{
    void* pfManager;                        // 0x00
    Value_14063F210* pValue;                          // 0x08
};

// The manager of a 0x8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014063F210
void* sub_000000014063F210(int nOp, HeapStorage_14063F210* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x8, 16);
        static_cast<HeapStorage_14063F210*>(pDst)->pValue = pMemory ? new (pMemory) Value_14063F210(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14063F210*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140640F60 : (void*)&sub_0000000140641040;
    case 1:
        static_cast<HeapStorage_14063F210*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14063F210* pValue = pSrc->pValue;
        if (pValue)
            GetAllocator()->Free(pValue);
        return nullptr;
    }
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_14063F210*>(pDst) = Info_14063F210(sub_0000000140599D30(), sub_0000000140599D30(), Name_14063F210());
        return nullptr;
    }
    }
    return nullptr;
}
