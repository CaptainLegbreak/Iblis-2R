#include "D2R/Allocator.h"

struct Storage_1407008B0;
void* sub_00000001407008B0(int nOp, Storage_1407008B0* pSrc, void* pDst);   // 0x00000001407008B0
struct Storage_140700990;
void* sub_0000000140700990(int nOp, Storage_140700990* pSrc, void* pDst);   // 0x0000000140700990
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140548BD0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_140548BD0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140548BD0* sub_0000000140548BD0(String_140548BD0* pString, const StringView_140548BD0* pSource);   // 0x0000000140548BD0
struct Pair_1406FDB20
{
    float x, y;
};
struct Value_1406FDB20
{
    String_140548BD0 tName;                 // 0x00
    unsigned char aUnknown28[0x20];   // 0x28
    Pair_1406FDB20 tPair48;   // 0x48
    int nValue50;   // 0x50
    Pair_1406FDB20 tPair54;   // 0x54
    int nValue5C;   // 0x5C

    Value_1406FDB20(const Value_1406FDB20& o)
    {
        sub_0000000140548BD0(&tName, reinterpret_cast<const StringView_140548BD0*>(&o));
        tPair48 = o.tPair48;
        nValue50 = o.nValue50;
        tPair54 = o.tPair54;
        nValue5C = o.nValue5C;
    }
};
int sub_000000014053F380();   // 0x000000014053F380

struct Name_1406FDB20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1406FDB20() : pData(nullptr), nSize(0) {}
};
struct Info_1406FDB20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1406FDB20 tName;                        // 0x08

    Info_1406FDB20(int nSignature, int nType, Name_1406FDB20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1406FDB20
{
    void* pfManager;                        // 0x00
    Value_1406FDB20* pValue;                          // 0x08
};

// The manager of a 0x60-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001406FDB20
void* sub_00000001406FDB20(int nOp, HeapStorage_1406FDB20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        static_cast<HeapStorage_1406FDB20*>(pDst)->pValue = pMemory ? new (pMemory) Value_1406FDB20(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1406FDB20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001407008B0 : (void*)&sub_0000000140700990;
    case 1:
        static_cast<HeapStorage_1406FDB20*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140548BD0* pValue = &pSrc->pValue->tName;
        if (pValue)
        {
            if (!pValue->bNotOwned)
            {
                char* pData = pValue->pData;
                sub_0000000140BB4BD0()->Free(pData);
            }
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

        *static_cast<Info_1406FDB20*>(pDst) = Info_1406FDB20(sub_000000014053F380(), sub_000000014053F380(), Name_1406FDB20());
        return nullptr;
    }
    }
    return nullptr;
}
