#include "D2R/Allocator.h"

struct Storage_140858B70;
void* sub_0000000140858B70(int nOp, Storage_140858B70* pSrc, void* pDst);   // 0x0000000140858B70
struct Storage_140858C50;
void* sub_0000000140858C50(int nOp, Storage_140858C50* pSrc, void* pDst);   // 0x0000000140858C50
struct Record_140854340
{
    Record_140854340(const Record_140854340& other);   // 0x0000000140854340
};
void sub_0000000140845F10(Record_140854340* pThis);   // 0x0000000140845F10
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_0000000140843FA0();   // 0x0000000140843FA0

struct Name_140855F80
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140855F80() : pData(nullptr), nSize(0) {}
};
struct Info_140855F80
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140855F80 tName;                        // 0x08

    Info_140855F80(int nSignature, int nType, Name_140855F80 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140855F80
{
    void* pfManager;                        // 0x00
    Record_140854340* pValue;                          // 0x08
};

// The manager of a 0x250-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140855F80
void* sub_0000000140855F80(int nOp, HeapStorage_140855F80* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x250, 16);
        static_cast<HeapStorage_140855F80*>(pDst)->pValue = pMemory ? new (pMemory) Record_140854340(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140855F80*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140858B70 : (void*)&sub_0000000140858C50;
    case 1:
        static_cast<HeapStorage_140855F80*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_140854340* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_0000000140845F10(pValue);
            GetAllocator()->Free(pValue);
        }
        return nullptr;
    }
    case 3:
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_140855F80*>(pDst) = Info_140855F80(sub_0000000140843FA0(), sub_0000000140843FA0(), Name_140855F80());
        return nullptr;
    }
    }
    return nullptr;
}
