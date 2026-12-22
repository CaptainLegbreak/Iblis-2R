#include "D2R/Allocator.h"

struct Storage_1408C6830;
void* sub_00000001408C6830(int nOp, Storage_1408C6830* pSrc, void* pDst);   // 0x00000001408C6830
struct Storage_1408C6940;
void* sub_00000001408C6940(int nOp, Storage_1408C6940* pSrc, void* pDst);   // 0x00000001408C6940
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
struct String_14005CDA0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    int Compare(const String_14005CDA0& o) const
    {
        unsigned long long n = o.nSize < nSize ? o.nSize : nSize;
        int r = n ? memcmp(pData, o.pData, n) : 0;
        if (!r)
            r = (int)nSize - (int)o.nSize;
        return r;
    }
    bool operator==(const String_14005CDA0& o) const { return Compare(o) == 0; }
};
struct StringView_14005CDA0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_14005CDA0* sub_000000014005CDA0(String_14005CDA0* pString, const StringView_14005CDA0* pSource);   // 0x000000014005CDA0
int sub_00000001408B5220();   // 0x00000001408B5220

struct Name_1408C4A20
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C4A20() : pData(nullptr), nSize(0) {}
};
struct Info_1408C4A20
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C4A20 tName;                        // 0x08

    Info_1408C4A20(int nSignature, int nType, Name_1408C4A20 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C4A20
{
    void* pfManager;                        // 0x00
    String_14005CDA0* pValue;                          // 0x08
};

// The manager of a 0x28-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C4A20
void* sub_00000001408C4A20(int nOp, HeapStorage_1408C4A20* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x28, 16);
        String_14005CDA0* pValue = static_cast<String_14005CDA0*>(pMemory);
        static_cast<HeapStorage_1408C4A20*>(pDst)->pValue = pValue ? (sub_000000014005CDA0(pValue, reinterpret_cast<const StringView_14005CDA0*>(pSrc->pValue)), pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C4A20*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408C6830 : (void*)&sub_00000001408C6940;
    case 1:
        static_cast<HeapStorage_1408C4A20*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_14005CDA0* pValue = pSrc->pValue;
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
        return *pSrc->pValue == *static_cast<String_14005CDA0*>(pDst) ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_1408C4A20*>(pDst) = Info_1408C4A20(sub_00000001408B5220(), sub_00000001408B5220(), Name_1408C4A20());
        return nullptr;
    }
    }
    return nullptr;
}
