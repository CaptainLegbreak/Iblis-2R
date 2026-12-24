#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_14132B2C0
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_000000014171EB90[];   // 0x000000014171EB90
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141378B00(ProtoString_14132B2C0* text)
{
    if (text != g_0000000141CFBD30 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140B3AC60()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Element_1406B4820
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_1406B4820
{
    Element_1406B4820** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Message_141378B00
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x20];
    ProtoString_14132B2C0* p40;       // 0x40
    char _unk0x48[8];
    Array_1406B4820 tItems;
    char _unk0x60[8];
    ProtoString_14132B2C0* p68;       // 0x68
    char _unk0x70[0x8];
    ProtoString_14132B2C0* p78;       // 0x78
};

// Destroy the strings and release the message if requested.
// 0x0000000141378B00
Message_141378B00* sub_0000000141378B00(Message_141378B00* pThis, unsigned int nFlags)
{
    pThis->vptr = g_000000014171EB90;
    DestroyString_141378B00(pThis->p40);
    DestroyString_141378B00(pThis->p68);
    DestroyString_141378B00(pThis->p78);
    sub_00000001406B4820(&pThis->tItems);
    if (pThis->nCapacity >= 0)
    {
        auto data = pThis->pData;
        sub_0000000140B3AC60()->Free(data);
    }
    pThis->vptr = g_000000014167F0C8;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
