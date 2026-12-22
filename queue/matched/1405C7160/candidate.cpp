#include "D2R/Allocator.h"

struct Storage_1405D2140;
void* sub_00000001405D2140(int nOp, Storage_1405D2140* pSrc, void* pDst);   // 0x00000001405D2140
struct Storage_1405D2220;
void* sub_00000001405D2220(int nOp, Storage_1405D2220* pSrc, void* pDst);   // 0x00000001405D2220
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

struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_140237810
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
struct Group_1405C7160
{
    float x, y;
    int n;
};
struct Value_1405C7160
{
    String_140237810 tName;                 // 0x00
    unsigned char aUnknown28[0x30];         // 0x28
    int nValue58;                           // 0x58
    Group_1405C7160 tGroup5C;               // 0x5C
    bool bValue68;                          // 0x68

    Value_1405C7160(const Value_1405C7160& o)
    {
        sub_0000000140237810(&tName, reinterpret_cast<const StringView_140237810*>(&o));
        nValue58 = o.nValue58;
        tGroup5C = o.tGroup5C;
        bValue68 = o.bValue68;
    }
};
int sub_000000014059B430();   // 0x000000014059B430

struct Name_1405C7160
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C7160() : pData(nullptr), nSize(0) {}
};
struct Info_1405C7160
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C7160 tName;                        // 0x08

    Info_1405C7160(int nSignature, int nType, Name_1405C7160 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405C7160
{
    void* pfManager;                        // 0x00
    Value_1405C7160* pValue;                          // 0x08
};

// The manager of a 0x70-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405C7160
void* sub_00000001405C7160(int nOp, HeapStorage_1405C7160* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x70, 16);
        static_cast<HeapStorage_1405C7160*>(pDst)->pValue = pMemory ? new (pMemory) Value_1405C7160(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405C7160*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D2140 : (void*)&sub_00000001405D2220;
    case 1:
        static_cast<HeapStorage_1405C7160*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140237810* pValue = &pSrc->pValue->tName;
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

        *static_cast<Info_1405C7160*>(pDst) = Info_1405C7160(sub_000000014059B430(), sub_000000014059B430(), Name_1405C7160());
        return nullptr;
    }
    }
    return nullptr;
}
