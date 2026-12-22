#include "D2R/Allocator.h"

struct Storage_1408CB1F0;
void* sub_00000001408CB1F0(int nOp, Storage_1408CB1F0* pSrc, void* pDst);   // 0x00000001408CB1F0
struct Storage_1408CB2D0;
void* sub_00000001408CB2D0(int nOp, Storage_1408CB2D0* pSrc, void* pDst);   // 0x00000001408CB2D0
struct String_140237810;
String_140237810* sub_0000000140237810(String_140237810* pThis, const String_140237810* pOther);   // 0x0000000140237810
int sub_00000001405BA710();   // 0x00000001405BA710

struct Name_1408C8440
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C8440() : pData(nullptr), nSize(0) {}
};
struct Info_1408C8440
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C8440 tName;                        // 0x08

    Info_1408C8440(int nSignature, int nType, Name_1408C8440 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C8440
{
    void* pfManager;                        // 0x00
    String_140237810* pValue;                          // 0x08
};

// The manager of a 0x58-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C8440
void* sub_00000001408C8440(int nOp, HeapStorage_1408C8440* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 16);
        static_cast<HeapStorage_1408C8440*>(pDst)->pValue = pMemory ? sub_0000000140237810(static_cast<String_140237810*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C8440*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CB1F0 : (void*)&sub_00000001408CB2D0;
    case 1:
        static_cast<HeapStorage_1408C8440*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140237810* pValue = pSrc->pValue;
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

        *static_cast<Info_1408C8440*>(pDst) = Info_1408C8440(sub_00000001405BA710(), sub_00000001405BA710(), Name_1408C8440());
        return nullptr;
    }
    }
    return nullptr;
}
