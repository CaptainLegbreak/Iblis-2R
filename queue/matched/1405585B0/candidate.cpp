#include "D2R/Allocator.h"

struct Storage_140563590;
void* sub_0000000140563590(int nOp, Storage_140563590* pSrc, void* pDst);   // 0x0000000140563590
struct Storage_140563670;
void* sub_0000000140563670(int nOp, Storage_140563670* pSrc, void* pDst);   // 0x0000000140563670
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

struct String_1401F2B60
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18
};
struct StringView_1401F2B60
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
String_1401F2B60* sub_00000001401F2B60(String_1401F2B60* pString, const StringView_1401F2B60* pSource);   // 0x00000001401F2B60
struct Group_1405585B0
{
    float x, y;
    int n;
};
struct Value_1405585B0
{
    String_1401F2B60 tName;                 // 0x00
    unsigned char aUnknown28[0x30];         // 0x28
    int nValue58;                           // 0x58
    Group_1405585B0 tGroup5C;               // 0x5C
    bool bValue68;                          // 0x68

    Value_1405585B0(const Value_1405585B0& o)
    {
        sub_00000001401F2B60(&tName, reinterpret_cast<const StringView_1401F2B60*>(&o));
        nValue58 = o.nValue58;
        tGroup5C = o.tGroup5C;
        bValue68 = o.bValue68;
    }
};
int sub_000000014052CB00();   // 0x000000014052CB00

struct Name_1405585B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1405585B0() : pData(nullptr), nSize(0) {}
};
struct Info_1405585B0
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1405585B0 tName;                        // 0x08

    Info_1405585B0(int nSignature, int nType, Name_1405585B0 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1405585B0
{
    void* pfManager;                        // 0x00
    Value_1405585B0* pValue;                          // 0x08
};

// The manager of a 0x70-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001405585B0
void* sub_00000001405585B0(int nOp, HeapStorage_1405585B0* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x70, 16);
        static_cast<HeapStorage_1405585B0*>(pDst)->pValue = pMemory ? new (pMemory) Value_1405585B0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1405585B0*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140563590 : (void*)&sub_0000000140563670;
    case 1:
        static_cast<HeapStorage_1405585B0*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1401F2B60* pValue = &pSrc->pValue->tName;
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

        *static_cast<Info_1405585B0*>(pDst) = Info_1405585B0(sub_000000014052CB00(), sub_000000014052CB00(), Name_1405585B0());
        return nullptr;
    }
    }
    return nullptr;
}
