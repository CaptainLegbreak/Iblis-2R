#include "D2R/Allocator.h"

struct Storage_1408CB710;
void* sub_00000001408CB710(int nOp, Storage_1408CB710* pSrc, void* pDst);   // 0x00000001408CB710
struct Storage_1408CB840;
void* sub_00000001408CB840(int nOp, Storage_1408CB840* pSrc, void* pDst);   // 0x00000001408CB840
struct Value_1408C8930
{
    unsigned int aData[9];   // 0x00
};
int sub_00000001408B55E0();   // 0x00000001408B55E0
extern int g_0000000141F6C978;   // 0x0000000141F6C978
inline int TypeIndex_1408C8930()
{
    static int s_nId = g_0000000141F6C978++;
    return s_nId;
}

struct Name_1408C8930
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C8930() : pData(nullptr), nSize(0) {}
};
struct Info_1408C8930
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C8930 tName;                        // 0x08

    Info_1408C8930(int nSignature, int nType, Name_1408C8930 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C8930
{
    void* pfManager;                        // 0x00
    Value_1408C8930* pValue;                          // 0x08
};

// The manager of a 0x24-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C8930
void* sub_00000001408C8930(int nOp, HeapStorage_1408C8930* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x24, 16);
        static_cast<HeapStorage_1408C8930*>(pDst)->pValue = pMemory ? new (pMemory) Value_1408C8930(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C8930*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CB710 : (void*)&sub_00000001408CB840;
    case 1:
        static_cast<HeapStorage_1408C8930*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_1408C8930* pValue = pSrc->pValue;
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
        int nType = TypeIndex_1408C8930();
        *static_cast<Info_1408C8930*>(pDst) = Info_1408C8930(sub_00000001408B55E0(), nType, Name_1408C8930());
        return nullptr;
    }
    }
    return nullptr;
}
