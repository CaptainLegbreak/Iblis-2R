#include "D2R/Allocator.h"

struct Storage_1408CA070;
void* sub_00000001408CA070(int nOp, Storage_1408CA070* pSrc, void* pDst);   // 0x00000001408CA070
struct Storage_1408CA150;
void* sub_00000001408CA150(int nOp, Storage_1408CA150* pSrc, void* pDst);   // 0x00000001408CA150
struct Record_1408C5840
{
    Record_1408C5840(const Record_1408C5840& other);   // 0x00000001408C5840
};
void sub_00000001408B7390(Record_1408C5840* pThis);   // 0x00000001408B7390
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_00000001408B53A0();   // 0x00000001408B53A0

struct Name_1408C7480
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C7480() : pData(nullptr), nSize(0) {}
};
struct Info_1408C7480
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C7480 tName;                        // 0x08

    Info_1408C7480(int nSignature, int nType, Name_1408C7480 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C7480
{
    void* pfManager;                        // 0x00
    Record_1408C5840* pValue;                          // 0x08
};

// The manager of a 0x250-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C7480
void* sub_00000001408C7480(int nOp, HeapStorage_1408C7480* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x250, 16);
        static_cast<HeapStorage_1408C7480*>(pDst)->pValue = pMemory ? new (pMemory) Record_1408C5840(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C7480*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA070 : (void*)&sub_00000001408CA150;
    case 1:
        static_cast<HeapStorage_1408C7480*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Record_1408C5840* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_00000001408B7390(pValue);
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

        *static_cast<Info_1408C7480*>(pDst) = Info_1408C7480(sub_00000001408B53A0(), sub_00000001408B53A0(), Name_1408C7480());
        return nullptr;
    }
    }
    return nullptr;
}
