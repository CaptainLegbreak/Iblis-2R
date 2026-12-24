#include "D2R/Allocator.h"

struct Storage_1408584E0;
void* sub_00000001408584E0(int nOp, Storage_1408584E0* pSrc, void* pDst);   // 0x00000001408584E0
struct Storage_1408585C0;
void* sub_00000001408585C0(int nOp, Storage_1408585C0* pSrc, void* pDst);   // 0x00000001408585C0
struct Record_140854250;
Record_140854250* sub_0000000140854250(Record_140854250* pThis, const Record_140854250* pOther);   // 0x0000000140854250
void sub_0000000140533370(Record_140854250* pThis);   // 0x0000000140533370
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_0000000140843F40();   // 0x0000000140843F40

struct Name_140855A10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140855A10() : pData(nullptr), nSize(0) {}
};
struct Info_140855A10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140855A10 tName;                        // 0x08

    Info_140855A10(int nSignature, int nType, Name_140855A10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140855A10
{
    void* pfManager;                        // 0x00
    Record_140854250* pValue;                          // 0x08
};

// The manager of a 0x148-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140855A10
void* sub_0000000140855A10(int nOp, HeapStorage_140855A10* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x148, 16);
        static_cast<HeapStorage_140855A10*>(pDst)->pValue = pMemory ? sub_0000000140854250(static_cast<Record_140854250*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140855A10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408584E0 : (void*)&sub_00000001408585C0;
    case 1:
        static_cast<HeapStorage_140855A10*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_140854250* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_0000000140533370(pValue);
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

        *static_cast<Info_140855A10*>(pDst) = Info_140855A10(sub_0000000140843F40(), sub_0000000140843F40(), Name_140855A10());
        return nullptr;
    }
    }
    return nullptr;
}
