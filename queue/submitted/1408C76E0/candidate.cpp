#include "D2R/Allocator.h"

struct Storage_1408CA300;
void* sub_00000001408CA300(int nOp, Storage_1408CA300* pSrc, void* pDst);   // 0x00000001408CA300
struct Storage_1408CA3E0;
void* sub_00000001408CA3E0(int nOp, Storage_1408CA3E0* pSrc, void* pDst);   // 0x00000001408CA3E0
struct Object_1408C5930
{
    Object_1408C5930(const Object_1408C5930& other);   // 0x00000001408C5930
};
void sub_00000001408B7170(Object_1408C5930* pThis);   // 0x00000001408B7170
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_00000001408B5400();   // 0x00000001408B5400

struct Name_1408C76E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C76E0() : pData(nullptr), nSize(0) {}
};
struct Info_1408C76E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C76E0 tName;                        // 0x08

    Info_1408C76E0(int nSignature, int nType, Name_1408C76E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C76E0
{
    void* pfManager;                        // 0x00
    Object_1408C5930* pValue;                          // 0x08
};

// The manager of a 0x2D0-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C76E0
void* sub_00000001408C76E0(int nOp, HeapStorage_1408C76E0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x2D0, 16);
        static_cast<HeapStorage_1408C76E0*>(pDst)->pValue = pMemory ? new (pMemory) Object_1408C5930(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C76E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA300 : (void*)&sub_00000001408CA3E0;
    case 1:
        static_cast<HeapStorage_1408C76E0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Object_1408C5930* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_00000001408B7170(pValue);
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

        *static_cast<Info_1408C76E0*>(pDst) = Info_1408C76E0(sub_00000001408B5400(), sub_00000001408B5400(), Name_1408C76E0());
        return nullptr;
    }
    }
    return nullptr;
}
