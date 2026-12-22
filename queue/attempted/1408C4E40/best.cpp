#include "D2R/Allocator.h"

struct Storage_1408C6C50;
void* sub_00000001408C6C50(int nOp, Storage_1408C6C50* pSrc, void* pDst);   // 0x00000001408C6C50
struct Storage_1408C6D60;
void* sub_00000001408C6D60(int nOp, Storage_1408C6D60* pSrc, void* pDst);   // 0x00000001408C6D60
struct String_1404D4AF0;
String_1404D4AF0* sub_00000001404D4AF0(String_1404D4AF0* pThis, const String_1404D4AF0* pOther);   // 0x00000001404D4AF0
int sub_00000001408B52E0();   // 0x00000001408B52E0

struct Name_1408C4E40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C4E40() : pData(nullptr), nSize(0) {}
};
struct Info_1408C4E40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C4E40 tName;                        // 0x08

    Info_1408C4E40(int nSignature, int nType, Name_1408C4E40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C4E40
{
    void* pfManager;                        // 0x00
    String_1404D4AF0* pValue;                          // 0x08
};

// The manager of a 0x98-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C4E40
void* sub_00000001408C4E40(int nOp, HeapStorage_1408C4E40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x98, 16);
        static_cast<HeapStorage_1408C4E40*>(pDst)->pValue = pMemory ? sub_00000001404D4AF0(static_cast<String_1404D4AF0*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C4E40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C6C50 : (void*)&sub_00000001408C6D60;
    case 1:
        static_cast<HeapStorage_1408C4E40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1404D4AF0* pValue = pSrc->pValue;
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

        *static_cast<Info_1408C4E40*>(pDst) = Info_1408C4E40(sub_00000001408B52E0(), sub_00000001408B52E0(), Name_1408C4E40());
        return nullptr;
    }
    }
    return nullptr;
}
