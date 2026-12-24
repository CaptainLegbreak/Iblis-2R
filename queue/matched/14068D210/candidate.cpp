#include "D2R/Allocator.h"

struct Storage_14068FA70;
void* sub_000000014068FA70(int nOp, Storage_14068FA70* pSrc, void* pDst);   // 0x000000014068FA70
struct Storage_14068FB50;
void* sub_000000014068FB50(int nOp, Storage_14068FB50* pSrc, void* pDst);   // 0x000000014068FB50
struct Value_14068D210
{
    unsigned int aData[11];   // 0x00
};
int sub_0000000140685BD0();   // 0x0000000140685BD0

struct Name_14068D210
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068D210() : pData(nullptr), nSize(0) {}
};
struct Info_14068D210
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068D210 tName;                        // 0x08

    Info_14068D210(int nSignature, int nType, Name_14068D210 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14068D210
{
    void* pfManager;                        // 0x00
    Value_14068D210* pValue;                          // 0x08
};

// The manager of a 0x2C-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014068D210
void* sub_000000014068D210(int nOp, HeapStorage_14068D210* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x2C, 16);
        static_cast<HeapStorage_14068D210*>(pDst)->pValue = pMemory ? new (pMemory) Value_14068D210(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14068D210*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014068FA70 : (void*)&sub_000000014068FB50;
    case 1:
        static_cast<HeapStorage_14068D210*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14068D210* pValue = pSrc->pValue;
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

        *static_cast<Info_14068D210*>(pDst) = Info_14068D210(sub_0000000140685BD0(), sub_0000000140685BD0(), Name_14068D210());
        return nullptr;
    }
    }
    return nullptr;
}
