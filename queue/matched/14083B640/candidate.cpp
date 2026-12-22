#include "D2R/Allocator.h"

struct Storage_14083C3D0;
void* sub_000000014083C3D0(int nOp, Storage_14083C3D0* pSrc, void* pDst);   // 0x000000014083C3D0
struct Storage_14083C4B0;
void* sub_000000014083C4B0(int nOp, Storage_14083C4B0* pSrc, void* pDst);   // 0x000000014083C4B0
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

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
struct View_140111C30
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};
String_140035890* sub_0000000140111C30(String_140035890* pString, const View_140111C30* pSource);   // 0x0000000140111C30
struct Value_14083B640
{
    String_140035890 tName;                 // 0x00
    unsigned char aUnknown28[0x90];   // 0x28
    int nValueB8;   // 0xB8
    bool bValueBC;   // 0xBC

    Value_14083B640(const Value_14083B640& o)
    {
        sub_0000000140111C30(&tName, reinterpret_cast<const View_140111C30*>(&o));
        nValueB8 = o.nValueB8;
        bValueBC = o.bValueBC;
    }
};
int sub_0000000140835060();   // 0x0000000140835060

struct Name_14083B640
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_14083B640() : pData(nullptr), nSize(0) {}
};
struct Info_14083B640
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_14083B640 tName;                        // 0x08

    Info_14083B640(int nSignature, int nType, Name_14083B640 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_14083B640
{
    void* pfManager;                        // 0x00
    Value_14083B640* pValue;                          // 0x08
};

// The manager of a 0xC0-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x000000014083B640
void* sub_000000014083B640(int nOp, HeapStorage_14083B640* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0xC0, 16);
        static_cast<HeapStorage_14083B640*>(pDst)->pValue = pMemory ? new (pMemory) Value_14083B640(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_14083B640*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_000000014083C3D0 : (void*)&sub_000000014083C4B0;
    case 1:
        static_cast<HeapStorage_14083B640*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        String_140035890* pValue = &pSrc->pValue->tName;
        if (pValue)
        {
            if ((long long)pValue->nCapacity >= 0)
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

        *static_cast<Info_14083B640*>(pDst) = Info_14083B640(sub_0000000140835060(), sub_0000000140835060(), Name_14083B640());
        return nullptr;
    }
    }
    return nullptr;
}
