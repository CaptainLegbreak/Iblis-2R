#include "D2R/Allocator.h"

struct Storage_14060BFC0;
void* sub_000000014060BFC0(int nOp, Storage_14060BFC0* pSrc, void* pDst);   // 0x000000014060BFC0
struct Storage_14060C0B0;
void* sub_000000014060C0B0(int nOp, Storage_14060C0B0* pSrc, void* pDst);   // 0x000000014060C0B0
struct Value_14060A4D0
{
    Value_14060A4D0(const Value_14060A4D0& other);   // 0x000000014060B620
};
void sub_00000001404CA380(Value_14060A4D0* pThis);   // 0x00000001404CA380
// iblis: differs the destructor of the held value, called here as a free function with the value as this
bool sub_000000014060C190(void* pValue, void* pOther);   // 0x000000014060C190
int sub_000000014060AF50();   // 0x000000014060AF50

struct Name_14060BE00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14060BE00() : pData(nullptr), nSize(0) {}
};
struct Info_14060BE00
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14060BE00 tName;                        // 0x08

    Info_14060BE00(int nSignature, int nType, Name_14060BE00 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14060BE00
{
    void* pfManager;                        // 0x00
    Value_14060A4D0* pValue;                          // 0x08
};

// The manager of a 0x18-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014060BE00
void* sub_000000014060BE00(int nOp, HeapStorage_14060BE00* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x18, 16);
        static_cast<HeapStorage_14060BE00*>(pDst)->pValue = pMemory ? new (pMemory) Value_14060A4D0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14060BE00*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014060BFC0 : (void*)&sub_000000014060C0B0;
    case 1:
        static_cast<HeapStorage_14060BE00*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Value_14060A4D0* pValue = pSrc->pValue;
        if (pValue)
        {
            sub_00000001404CA380(pValue);
            GetAllocator()->Free(pValue);
        }
        return nullptr;
    }
    case 3:
        return sub_000000014060C190(pSrc->pValue, pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_14060BE00*>(pDst) = Info_14060BE00(sub_000000014060AF50(), sub_000000014060AF50(), Name_14060BE00());
        return nullptr;
    }
    }
    return nullptr;
}
