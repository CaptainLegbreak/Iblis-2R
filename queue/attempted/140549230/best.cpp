#include "D2R/Allocator.h"

struct Storage_1405499A0;
void* sub_00000001405499A0(int nOp, Storage_1405499A0* pSrc, void* pDst);   // 0x00000001405499A0
struct Storage_140549AB0;
void* sub_0000000140549AB0(int nOp, Storage_140549AB0* pSrc, void* pDst);   // 0x0000000140549AB0
struct String_140548BD0;
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pThis, const String_140548BD0* pOther);   // 0x0000000140548BD0
int sub_00000001405483C0();   // 0x00000001405483C0

struct Name_140549230
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140549230() : pData(nullptr), nSize(0) {}
};
struct Info_140549230
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140549230 tName;                        // 0x08

    Info_140549230(int nSignature, int nType, Name_140549230 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140549230
{
    void* pfManager;                        // 0x00
    String_140548BD0* pValue;                          // 0x08
};

// The manager of a 0x48-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140549230
void* sub_0000000140549230(int nOp, HeapStorage_140549230* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x48, 16);
        static_cast<HeapStorage_140549230*>(pDst)->pValue = pMemory ? sub_0000000140548BD0(static_cast<String_140548BD0*>(pMemory), pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140549230*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405499A0 : (void*)&sub_0000000140549AB0;
    case 1:
        static_cast<HeapStorage_140549230*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140548BD0* pValue = pSrc->pValue;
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

        *static_cast<Info_140549230*>(pDst) = Info_140549230(sub_00000001405483C0(), sub_00000001405483C0(), Name_140549230());
        return nullptr;
    }
    }
    return nullptr;
}
