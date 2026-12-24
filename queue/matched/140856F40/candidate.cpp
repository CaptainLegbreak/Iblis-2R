#include "D2R/Allocator.h"

struct Storage_140859CF0;
void* sub_0000000140859CF0(int nOp, Storage_140859CF0* pSrc, void* pDst);   // 0x0000000140859CF0
struct Storage_140859DD0;
void* sub_0000000140859DD0(int nOp, Storage_140859DD0* pSrc, void* pDst);   // 0x0000000140859DD0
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
int sub_000000014054BC40();   // 0x000000014054BC40

struct Name_140856F40
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856F40() : pData(nullptr), nSize(0) {}
};
struct Info_140856F40
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856F40 tName;                        // 0x08

    Info_140856F40(int nSignature, int nType, Name_140856F40 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140856F40
{
    void* pfManager;                        // 0x00
    String_1401F2B60* pValue;                          // 0x08
};

// The manager of a 0x58-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140856F40
void* sub_0000000140856F40(int nOp, HeapStorage_140856F40* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x58, 16);
        String_1401F2B60* pValue = static_cast<String_1401F2B60*>(pMemory);
        static_cast<HeapStorage_140856F40*>(pDst)->pValue = pValue ? (sub_00000001401F2B60(pValue, reinterpret_cast<const StringView_1401F2B60*>(pSrc->pValue)), pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140856F40*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859CF0 : (void*)&sub_0000000140859DD0;
    case 1:
        static_cast<HeapStorage_140856F40*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_1401F2B60* pValue = pSrc->pValue;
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

        *static_cast<Info_140856F40*>(pDst) = Info_140856F40(sub_000000014054BC40(), sub_000000014054BC40(), Name_140856F40());
        return nullptr;
    }
    }
    return nullptr;
}
