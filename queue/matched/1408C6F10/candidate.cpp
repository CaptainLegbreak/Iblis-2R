#include "D2R/Allocator.h"

struct Storage_1408C99E0;
void* sub_00000001408C99E0(int nOp, Storage_1408C99E0* pSrc, void* pDst);   // 0x00000001408C99E0
struct Storage_1408C9AC0;
void* sub_00000001408C9AC0(int nOp, Storage_1408C9AC0* pSrc, void* pDst);   // 0x00000001408C9AC0
struct Record_1408C5750;
Record_1408C5750* sub_00000001408C5750(Record_1408C5750* pThis, const Record_1408C5750* pOther);   // 0x00000001408C5750
void sub_00000001405A1CA0(Record_1408C5750* pThis);   // 0x00000001405A1CA0
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_00000001408B5340();   // 0x00000001408B5340

struct Name_1408C6F10
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C6F10() : pData(nullptr), nSize(0) {}
};
struct Info_1408C6F10
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C6F10 tName;                        // 0x08

    Info_1408C6F10(int nSignature, int nType, Name_1408C6F10 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C6F10
{
    void* pfManager;                        // 0x00
    Record_1408C5750* pValue;                          // 0x08
};

// The manager of a 0x148-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C6F10
void* sub_00000001408C6F10(int nOp, HeapStorage_1408C6F10* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x148, 16);
        static_cast<HeapStorage_1408C6F10*>(pDst)->pValue = pMemory ? sub_00000001408C5750(static_cast<Record_1408C5750*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C6F10*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C99E0 : (void*)&sub_00000001408C9AC0;
    case 1:
        static_cast<HeapStorage_1408C6F10*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_1408C5750* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_00000001405A1CA0(pValue);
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

        *static_cast<Info_1408C6F10*>(pDst) = Info_1408C6F10(sub_00000001408B5340(), sub_00000001408B5340(), Name_1408C6F10());
        return nullptr;
    }
    }
    return nullptr;
}
