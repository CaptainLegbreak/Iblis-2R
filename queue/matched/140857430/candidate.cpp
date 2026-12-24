#include "D2R/Allocator.h"

struct Storage_14085A210;
void* sub_000000014085A210(int nOp, Storage_14085A210* pSrc, void* pDst);   // 0x000000014085A210
struct Storage_14085A340;
void* sub_000000014085A340(int nOp, Storage_14085A340* pSrc, void* pDst);   // 0x000000014085A340
struct Value_140857430
{
    unsigned int aData[9];   // 0x00
};
int sub_00000001408441E0();   // 0x00000001408441E0
extern int g_0000000141E7D6F4;   // 0x0000000141E7D6F4
inline int TypeIndex_140857430()
{
    static int s_nId = g_0000000141E7D6F4++;
    return s_nId;
}

struct Name_140857430
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140857430() : pData(nullptr), nSize(0) {}
};
struct Info_140857430
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140857430 tName;                        // 0x08

    Info_140857430(int nSignature, int nType, Name_140857430 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140857430
{
    void* pfManager;                        // 0x00
    Value_140857430* pValue;                          // 0x08
};

// The manager of a 0x24-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140857430
void* sub_0000000140857430(int nOp, HeapStorage_140857430* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x24, 16);
        static_cast<HeapStorage_140857430*>(pDst)->pValue = pMemory ? new (pMemory) Value_140857430(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140857430*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014085A210 : (void*)&sub_000000014085A340;
    case 1:
        static_cast<HeapStorage_140857430*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_140857430* pValue = pSrc->pValue;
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
        int nType = TypeIndex_140857430();
        *static_cast<Info_140857430*>(pDst) = Info_140857430(sub_00000001408441E0(), nType, Name_140857430());
        return nullptr;
    }
    }
    return nullptr;
}
