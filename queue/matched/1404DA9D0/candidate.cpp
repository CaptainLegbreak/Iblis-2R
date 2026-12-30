#include "D2R/Allocator.h"

struct Storage_1404DB140;
void* sub_00000001404DB140(int nOp, Storage_1404DB140* pSrc, void* pDst);   // 0x00000001404DB140
struct Storage_1404DB250;
void* sub_00000001404DB250(int nOp, Storage_1404DB250* pSrc, void* pDst);   // 0x00000001404DB250
extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// String with a 16-byte inline buffer; the capacity's top bit marks storage it does not own.
// Bytes first, then lengths.
inline int CompareText(const char* pLeft, unsigned long long nLeft, const char* pRight, unsigned long long nRight)
{
    unsigned long long nCompare = nLeft;
    if (nRight < nLeft)
        nCompare = nRight;
    if (nCompare)
    {
        int nResult = memcmp(pLeft, pRight, nCompare);
        if (nResult)
            return nResult;
    }
    return (int)(nLeft - nRight);
}
// Text that belongs to someone else.
struct TextView
{
    const char* pText;                      // 0x00
    unsigned long long nLength;             // 0x08

    TextView(const char* pTextIn, unsigned long long nLengthIn) : pText(pTextIn), nLength(nLengthIn) {}
    int Compare(TextView tOther) const { return CompareText(pText, nLength, tOther.pText, tOther.nLength); }
};
struct String_1404DA380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    int Compare(const String_1404DA380& o) const { return TextView(pData, nSize).Compare(TextView(o.pData, o.nSize)); }
    bool operator==(const String_1404DA380& o) const { return Compare(o) == 0; }
};
struct StringView_1404DA380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380
int sub_00000001404D9B70();   // 0x00000001404D9B70

struct Name_1404DA9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1404DA9D0() : pData(nullptr), nSize(0) {}
};
struct Info_1404DA9D0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1404DA9D0 tName;                        // 0x08

    Info_1404DA9D0(int nSignature, int nType, Name_1404DA9D0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1404DA9D0
{
    void* pfManager;                        // 0x00
    String_1404DA380* pValue;                          // 0x08
};

// The manager of a 0x48-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001404DA9D0
void* sub_00000001404DA9D0(int nOp, HeapStorage_1404DA9D0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x48, 16);
        static_cast<HeapStorage_1404DA9D0*>(pDst)->pValue = pMemory ? sub_00000001404DA380(static_cast<String_1404DA380*>(pMemory), reinterpret_cast<const StringView_1404DA380*>(pSrc->pValue)) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1404DA9D0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001404DB140 : (void*)&sub_00000001404DB250;
        static_cast<HeapStorage_1404DA9D0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 1:
        static_cast<HeapStorage_1404DA9D0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1404DA380* pValue = pSrc->pValue;
        if (pValue)
        {
            if (!pValue->bNotOwned)
            {
                char* pData = pValue->pData;
                sub_0000000140B3AC60()->Free(pData);
            }
            GetAllocator()->Free(pValue);
        }
        return nullptr;
    }
    case 3:
        return *pSrc->pValue == *static_cast<String_1404DA380*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1404DA9D0*>(pDst) = Info_1404DA9D0(sub_00000001404D9B70(), sub_00000001404D9B70(), Name_1404DA9D0());
        return nullptr;
    }
    }
    return nullptr;
}
