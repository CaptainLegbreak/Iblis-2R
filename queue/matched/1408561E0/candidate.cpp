#include "D2R/Allocator.h"

struct Storage_140858E00;
void* sub_0000000140858E00(int nOp, Storage_140858E00* pSrc, void* pDst);   // 0x0000000140858E00
struct Storage_140858EE0;
void* sub_0000000140858EE0(int nOp, Storage_140858EE0* pSrc, void* pDst);   // 0x0000000140858EE0
struct Object_140854430
{
    Object_140854430(const Object_140854430& other);   // 0x0000000140854430
};
void sub_0000000140845CF0(Object_140854430* pThis);   // 0x0000000140845CF0
// iblis: differs the destructor of the held value, called here as a free function with the value as this
int sub_0000000140844000();   // 0x0000000140844000

struct Name_1408561E0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408561E0() : pData(nullptr), nSize(0) {}
};
struct Info_1408561E0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408561E0 tName;                        // 0x08

    Info_1408561E0(int nSignature, int nType, Name_1408561E0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408561E0
{
    void* pfManager;                        // 0x00
    Object_140854430* pValue;                          // 0x08
};

// The manager of a 0x2D0-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408561E0
void* sub_00000001408561E0(int nOp, HeapStorage_1408561E0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x2D0, 16);
        static_cast<HeapStorage_1408561E0*>(pDst)->pValue = pMemory ? new (pMemory) Object_140854430(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408561E0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140858E00 : (void*)&sub_0000000140858EE0;
    case 1:
        static_cast<HeapStorage_1408561E0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Object_140854430* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_0000000140845CF0(pValue);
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

        *static_cast<Info_1408561E0*>(pDst) = Info_1408561E0(sub_0000000140844000(), sub_0000000140844000(), Name_1408561E0());
        return nullptr;
    }
    }
    return nullptr;
}
