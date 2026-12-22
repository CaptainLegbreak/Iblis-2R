#include "D2R/Allocator.h"

struct Storage_1405D22F0;
void* sub_00000001405D22F0(int nOp, Storage_1405D22F0* pSrc, void* pDst);   // 0x00000001405D22F0
struct Storage_1405D2400;
void* sub_00000001405D2400(int nOp, Storage_1405D2400* pSrc, void* pDst);   // 0x00000001405D2400
struct String_140035890;
String_140035890* sub_0000000140111C30(String_140035890* pThis, const String_140035890* pOther);   // 0x0000000140111C30
int sub_0000000140599E50();   // 0x0000000140599E50

struct Name_1405C7360
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7360() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7360
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7360 tName;                        // 0x08

    Info_1405C7360(int nSignature, int nType, Name_1405C7360 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405C7360
{
    void* pfManager;                        // 0x00
    String_140035890* pValue;                          // 0x08
};

// The manager of a 0xB8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405C7360
void* sub_00000001405C7360(int nOp, HeapStorage_1405C7360* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xB8, 16);
        static_cast<HeapStorage_1405C7360*>(pDst)->pValue = pMemory ? sub_0000000140111C30(static_cast<String_140035890*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405C7360*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D22F0 : (void*)&sub_00000001405D2400;
    case 1:
        static_cast<HeapStorage_1405C7360*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140035890* pValue = pSrc->pValue;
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

        *static_cast<Info_1405C7360*>(pDst) = Info_1405C7360(sub_0000000140599E50(), sub_0000000140599E50(), Name_1405C7360());
        return nullptr;
    }
    }
    return nullptr;
}
