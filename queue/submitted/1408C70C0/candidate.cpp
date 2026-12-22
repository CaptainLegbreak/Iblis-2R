#include "D2R/Allocator.h"

struct Storage_1408C9B90;
void* sub_00000001408C9B90(int nOp, Storage_1408C9B90* pSrc, void* pDst);   // 0x00000001408C9B90
struct Storage_1408C9C70;
void* sub_00000001408C9C70(int nOp, Storage_1408C9C70* pSrc, void* pDst);   // 0x00000001408C9C70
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
int sub_00000001405BA4D0();   // 0x00000001405BA4D0

struct Name_1408C70C0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C70C0() : pData(nullptr), nSize(0) {}
};
struct Info_1408C70C0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C70C0 tName;                        // 0x08

    Info_1408C70C0(int nSignature, int nType, Name_1408C70C0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C70C0
{
    void* pfManager;                        // 0x00
    String_140237810* pValue;                          // 0x08
};

// The manager of a 0x58-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C70C0
void* sub_00000001408C70C0(int nOp, HeapStorage_1408C70C0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 16);
        String_140237810* pValue = static_cast<String_140237810*>(pMemory);
        static_cast<HeapStorage_1408C70C0*>(pDst)->pValue = pValue ? (sub_0000000140237810(pValue, reinterpret_cast<const StringView_140237810*>(pSrc->pValue)), pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C70C0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C9B90 : (void*)&sub_00000001408C9C70;
    case 1:
        static_cast<HeapStorage_1408C70C0*>(pDst)->pValue = pSrc->pValue;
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
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1408C70C0*>(pDst) = Info_1408C70C0(sub_00000001405BA4D0(), sub_00000001405BA4D0(), Name_1408C70C0());
        return nullptr;
    }
    }
    return nullptr;
}
