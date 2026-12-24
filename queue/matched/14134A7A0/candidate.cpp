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
extern void* g_000000014171A028[];   // 0x000000014171A028
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_14134A7A0(ProtoString_14132B2C0* text)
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

struct Message_14134A7A0
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x28];
    ProtoString_14132B2C0* p48;       // 0x48
    ProtoString_14132B2C0* p50;       // 0x50
    ProtoString_14132B2C0* p58;       // 0x58
    ProtoString_14132B2C0* p60;       // 0x60
};

// Destroy the strings and release the message if requested.
// 0x000000014134A7A0
Message_14134A7A0* sub_000000014134A7A0(Message_14134A7A0* pThis, unsigned int nFlags)
{
    pThis->vptr = g_000000014171A028;
    DestroyString_14134A7A0(pThis->p48);
    DestroyString_14134A7A0(pThis->p50);
    DestroyString_14134A7A0(pThis->p58);
    DestroyString_14134A7A0(pThis->p60);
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
