#include "D2R/Allocator.h"

struct Storage_14083C8E0;
void* sub_000000014083C8E0(int nOp, Storage_14083C8E0* pSrc, void* pDst);   // 0x000000014083C8E0
struct Storage_14083C9C0;
void* sub_000000014083C9C0(int nOp, Storage_14083C9C0* pSrc, void* pDst);   // 0x000000014083C9C0
struct String_140035890;
String_140035890* sub_0000000140111C30(String_140035890* pThis, const String_140035890* pOther);   // 0x0000000140111C30
int sub_0000000140706300();   // 0x0000000140706300

struct Name_14083BB30
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083BB30() : pData(nullptr), nSize(0) {}
};
struct Info_14083BB30
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083BB30 tName;                        // 0x08

    Info_14083BB30(int nSignature, int nType, Name_14083BB30 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14083BB30
{
    void* pfManager;                        // 0x00
    String_140035890* pValue;                          // 0x08
};

// The manager of a 0x128-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014083BB30
void* sub_000000014083BB30(int nOp, HeapStorage_14083BB30* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x128, 16);
        static_cast<HeapStorage_14083BB30*>(pDst)->pValue = pMemory ? sub_0000000140111C30(static_cast<String_140035890*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14083BB30*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C8E0 : (void*)&sub_000000014083C9C0;
    case 1:
        static_cast<HeapStorage_14083BB30*>(pDst)->pValue = pSrc->pValue;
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

        *static_cast<Info_14083BB30*>(pDst) = Info_14083BB30(sub_0000000140706300(), sub_0000000140706300(), Name_14083BB30());
        return nullptr;
    }
    }
    return nullptr;
}
