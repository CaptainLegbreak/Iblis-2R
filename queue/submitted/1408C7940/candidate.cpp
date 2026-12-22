#include "D2R/Allocator.h"

struct Storage_1408CA590;
void* sub_00000001408CA590(int nOp, Storage_1408CA590* pSrc, void* pDst);   // 0x00000001408CA590
struct Storage_1408CA670;
void* sub_00000001408CA670(int nOp, Storage_1408CA670* pSrc, void* pDst);   // 0x00000001408CA670
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Payload_1402A5F60
{
    char data[0xB8];

    Payload_1402A5F60(const Payload_1402A5F60& other);   // 0x0000000140111C30
};

struct Inner_1408C5930
{
    unsigned char aData[0x98];
};

struct InnerCopy_1408C5930
{
    Inner_1408C5930 tInner;

    InnerCopy_1408C5930(const InnerCopy_1408C5930& other);
};

struct Object_1408C59C0
{
    Payload_1402A5F60 tPayload;                 // 0x000
    InnerCopy_1408C5930 tInner;                   // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168

    Object_1408C59C0(const Object_1408C59C0& other);   // 0x00000001408C59C0
};


// The owned-text check of the game's string: a negative capacity marks storage it does not own.
struct OwnedText_1408C7940
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140BB4BD0()->Free(pText);
        }
    }
};

int sub_00000001408B5460();   // 0x00000001408B5460

struct Name_1408C7940
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_1408C7940() : pData(nullptr), nSize(0) {}
};
struct Info_1408C7940
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_1408C7940 tName;                        // 0x08

    Info_1408C7940(int nSignature, int nType, Name_1408C7940 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_1408C7940
{
    void* pfManager;                        // 0x00
    Object_1408C59C0* pValue;               // 0x08
};

// The manager of a 0x170-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x00000001408C7940
void* sub_00000001408C7940(int nOp, HeapStorage_1408C7940* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x170, 16);
        static_cast<HeapStorage_1408C7940*>(pDst)->pValue = pMemory ? new (pMemory) Object_1408C59C0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_1408C7940*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_00000001408CA590 : (void*)&sub_00000001408CA670;
    case 1:
        static_cast<HeapStorage_1408C7940*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Object_1408C59C0* pValue = pSrc->pValue;
        if (pValue)
        {
            reinterpret_cast<OwnedText_1408C7940*>(&pValue->tInner)->Release();
            reinterpret_cast<OwnedText_1408C7940*>(&pValue->tPayload)->Release();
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

        *static_cast<Info_1408C7940*>(pDst) = Info_1408C7940(sub_00000001408B5460(), sub_00000001408B5460(), Name_1408C7940());
        return nullptr;
    }
    }
    return nullptr;
}
