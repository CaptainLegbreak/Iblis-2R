#include "D2R/Allocator.h"

struct Storage_140690C80;
void* sub_0000000140690C80(int nOp, Storage_140690C80* pSrc, void* pDst);   // 0x0000000140690C80
struct Storage_140690D60;
void* sub_0000000140690D60(int nOp, Storage_140690D60* pSrc, void* pDst);   // 0x0000000140690D60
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

struct String_1404DA380
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_1404DA380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_1404DA380* sub_00000001404DA380(String_1404DA380* pString, const StringView_1404DA380* pSource);   // 0x00000001404DA380
struct Point_14068DEF0
{
    float x, y;
    int n;
};
struct Value_14068DEF0
{
    String_1404DA380 tName;                 // 0x00
    unsigned char aUnknown28[0x20];         // 0x28
    Point_14068DEF0 tFirst;                 // 0x48
    Point_14068DEF0 tSecond;                // 0x54

    Value_14068DEF0(const Value_14068DEF0& o)
    {
        sub_00000001404DA380(&tName, reinterpret_cast<const StringView_1404DA380*>(&o));
        tFirst = o.tFirst;
        tSecond = o.tSecond;
    }
};
int sub_00000001404D0AE0();   // 0x00000001404D0AE0

struct Name_14068DEF0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14068DEF0() : pData(nullptr), nSize(0) {}
};
struct Info_14068DEF0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14068DEF0 tName;                        // 0x08

    Info_14068DEF0(int nSignature, int nType, Name_14068DEF0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14068DEF0
{
    void* pfManager;                        // 0x00
    Value_14068DEF0* pValue;                          // 0x08
};

// The manager of a 0x60-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014068DEF0
void* sub_000000014068DEF0(int nOp, HeapStorage_14068DEF0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x60, 16);
        static_cast<HeapStorage_14068DEF0*>(pDst)->pValue = pMemory ? new (pMemory) Value_14068DEF0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14068DEF0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140690C80 : (void*)&sub_0000000140690D60;
    case 1:
        static_cast<HeapStorage_14068DEF0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1404DA380* pValue = &pSrc->pValue->tName;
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
        return pSrc->pValue == pDst ? pDst : nullptr;
    case 4:
    case 5:
        return pSrc->pValue;
    case 8:
    {

        *static_cast<Info_14068DEF0*>(pDst) = Info_14068DEF0(sub_00000001404D0AE0(), sub_00000001404D0AE0(), Name_14068DEF0());
        return nullptr;
    }
    }
    return nullptr;
}
