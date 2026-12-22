#include "D2R/Allocator.h"

struct Storage_1408CAD30;
void* sub_00000001408CAD30(int nOp, Storage_1408CAD30* pSrc, void* pDst);   // 0x00000001408CAD30
struct Storage_1408CAE10;
void* sub_00000001408CAE10(int nOp, Storage_1408CAE10* pSrc, void* pDst);   // 0x00000001408CAE10
struct String_140035890;
String_140035890* sub_0000000140111C30(String_140035890* pThis, const String_140035890* pOther);   // 0x0000000140111C30
int sub_00000001408B54C0();   // 0x00000001408B54C0

struct Name_1408C8080
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C8080() : pData(nullptr), nSize(0) {}
};
struct Info_1408C8080
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C8080 tName;                        // 0x08

    Info_1408C8080(int nSignature, int nType, Name_1408C8080 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C8080
{
    void* pfManager;                        // 0x00
    String_140035890* pValue;                          // 0x08
};

// The manager of a 0xB8-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C8080
void* sub_00000001408C8080(int nOp, HeapStorage_1408C8080* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xB8, 16);
        static_cast<HeapStorage_1408C8080*>(pDst)->pValue = pMemory ? sub_0000000140111C30(static_cast<String_140035890*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C8080*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CAD30 : (void*)&sub_00000001408CAE10;
    case 1:
        static_cast<HeapStorage_1408C8080*>(pDst)->pValue = pSrc->pValue;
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

        *static_cast<Info_1408C8080*>(pDst) = Info_1408C8080(sub_00000001408B54C0(), sub_00000001408B54C0(), Name_1408C8080());
        return nullptr;
    }
    }
    return nullptr;
}
