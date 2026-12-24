#include "D2R/Allocator.h"

struct Storage_140859090;
void* sub_0000000140859090(int nOp, Storage_140859090* pSrc, void* pDst);   // 0x0000000140859090
struct Storage_140859170;
void* sub_0000000140859170(int nOp, Storage_140859170* pSrc, void* pDst);   // 0x0000000140859170
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Payload_14025E210
{
    char data[0xB8];

    Payload_14025E210(const Payload_14025E210& other);   // 0x00000001400F2880
};

struct Inner_140854430
{
    unsigned char aData[0x98];
};

struct InnerCopy_140854430
{
    Inner_140854430 tInner;

    InnerCopy_140854430(const InnerCopy_140854430& other);
};

struct Object_1408544C0
{
    Payload_14025E210 tPayload;                 // 0x000
    InnerCopy_140854430 tInner;                   // 0x0B8
    int n150;                               // 0x150
    int n154;                               // 0x154
    int n158;                               // 0x158
    int n15C;                               // 0x15C
    int n160;                               // 0x160
    int n164;                               // 0x164
    int n168;                               // 0x168

    Object_1408544C0(const Object_1408544C0& other);   // 0x00000001408544C0
};


// The owned-text check of the game's string: a negative capacity marks storage it does not own.
struct OwnedText_140856440
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10

    __forceinline void Release()
    {
        if (nCapacity >= 0)
        {
            char* pText = pData;
            sub_0000000140B3AC60()->Free(pText);
        }
    }
};

int sub_0000000140844060();   // 0x0000000140844060

struct Name_140856440
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    Name_140856440() : pData(nullptr), nSize(0) {}
};
struct Info_140856440
{
    int nTypeId;                            // 0x00
    int nSignatureId;                       // 0x04
    Name_140856440 tName;                        // 0x08

    Info_140856440(int nSignature, int nType, Name_140856440 tNameIn) : nTypeId(nType), nSignatureId(nSignature), tName(tNameIn) {}
};
struct HeapStorage_140856440
{
    void* pfManager;                        // 0x00
    Object_1408544C0* pValue;               // 0x08
};

// The manager of a 0x170-byte value held on the heap: copies it into a new block (0), moves the pointer (1),
// frees it (2), compares addresses (3), hands out the pointer (4, 5), makes a reference with one of the two
// reference managers (6, 7) and describes the type (8).
// 0x0000000140856440
void* sub_0000000140856440(int nOp, HeapStorage_140856440* pSrc, void* pDst)
{
    switch (nOp)
    {
    case 0:
    {
        void* pMemory = GetAllocator()->Allocate(0x170, 16);
        static_cast<HeapStorage_140856440*>(pDst)->pValue = pMemory ? new (pMemory) Object_1408544C0(*pSrc->pValue) : nullptr;
        return nullptr;
    }
    case 6:
    case 7:
        static_cast<HeapStorage_140856440*>(pDst)->pfManager = nOp == 6 ? (void*)&sub_0000000140859090 : (void*)&sub_0000000140859170;
    case 1:
        static_cast<HeapStorage_140856440*>(pDst)->pValue = pSrc->pValue;
        return nullptr;
    case 2:
    {
        Object_1408544C0* pValue = pSrc->pValue;
        if (pValue)
        {
            reinterpret_cast<OwnedText_140856440*>(&pValue->tInner)->Release();
            reinterpret_cast<OwnedText_140856440*>(&pValue->tPayload)->Release();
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

        *static_cast<Info_140856440*>(pDst) = Info_140856440(sub_0000000140844060(), sub_0000000140844060(), Name_140856440());
        return nullptr;
    }
    }
    return nullptr;
}
