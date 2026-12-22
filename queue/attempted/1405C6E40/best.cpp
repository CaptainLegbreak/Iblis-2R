#include "D2R/Allocator.h"

struct Storage_1405D1D20;
void* sub_00000001405D1D20(int nOp, Storage_1405D1D20* pSrc, void* pDst);   // 0x00000001405D1D20
struct Storage_1405D1E30;
void* sub_00000001405D1E30(int nOp, Storage_1405D1E30* pSrc, void* pDst);   // 0x00000001405D1E30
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

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
struct String_140237810
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    int Compare(const String_140237810& o) const
    {
        unsigned long long n = o.nSize < nSize ? o.nSize : nSize;
        int r = n ? memcmp(pData, o.pData, n) : 0;
        if (!r)
            r = (int)nSize - (int)o.nSize;
        return r;
    }
    bool operator==(const String_140237810& o) const { return Compare(o) == 0; }
};
struct StringView_140237810
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_140237810* sub_0000000140237810(String_140237810* pString, const StringView_140237810* pSource);   // 0x0000000140237810
int sub_0000000140599D90();   // 0x0000000140599D90

struct Name_1405C6E40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405C6E40() : pData(nullptr), nSize(0) {}
};
struct Info_1405C6E40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405C6E40 tName;                        // 0x08

    Info_1405C6E40(int nSignature, int nType, Name_1405C6E40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405C6E40
{
    void* pfManager;                        // 0x00
    String_140237810* pValue;                          // 0x08
};

// The manager of a 0x58-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405C6E40
void* sub_00000001405C6E40(int nOp, HeapStorage_1405C6E40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 16);
        static_cast<HeapStorage_1405C6E40*>(pDst)->pValue = pMemory ? sub_0000000140237810(static_cast<String_140237810*>(pMemory), reinterpret_cast<const StringView_140237810*>(pSrc->pValue)) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405C6E40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001405D1D20 : (void*)&sub_00000001405D1E30;
    case 1:
        static_cast<HeapStorage_1405C6E40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140237810* pValue = pSrc->pValue;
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
        return *pSrc->pValue == *static_cast<String_140237810*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1405C6E40*>(pDst) = Info_1405C6E40(sub_0000000140599D90(), sub_0000000140599D90(), Name_1405C6E40());
        return nullptr;
    }
    }
    return nullptr;
}
