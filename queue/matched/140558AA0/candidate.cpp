#include "D2R/Allocator.h"

struct Storage_140563B00;
void* sub_0000000140563B00(int nOp, Storage_140563B00* pSrc, void* pDst);   // 0x0000000140563B00
struct Storage_140563BE0;
void* sub_0000000140563BE0(int nOp, Storage_140563BE0* pSrc, void* pDst);   // 0x0000000140563BE0
struct Record_57D790;
Record_57D790* sub_000000014050ED80(Record_57D790* pThis, const Record_57D790* pOther);   // 0x000000014050ED80
int sub_000000014052C760();   // 0x000000014052C760

struct Name_140558AA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140558AA0() : pData(nullptr), nSize(0) {}
};
struct Info_140558AA0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140558AA0 tName;                        // 0x08

    Info_140558AA0(int nSignature, int nType, Name_140558AA0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140558AA0
{
    void* pfManager;                        // 0x00
    Record_57D790* pValue;                          // 0x08
};

// The manager of a 0xD8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140558AA0
void* sub_0000000140558AA0(int nOp, HeapStorage_140558AA0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xD8, 16);
        static_cast<HeapStorage_140558AA0*>(pDst)->pValue = pMemory ? sub_000000014050ED80(static_cast<Record_57D790*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140558AA0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563B00 : (void*)&sub_0000000140563BE0;
    case 1:
        static_cast<HeapStorage_140558AA0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_57D790* pValue = pSrc->pValue;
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

        *static_cast<Info_140558AA0*>(pDst) = Info_140558AA0(sub_000000014052C760(), sub_000000014052C760(), Name_140558AA0());
        return nullptr;
    }
    }
    return nullptr;
}
