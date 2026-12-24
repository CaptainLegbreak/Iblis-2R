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
extern void* g_000000014171A628[];   // 0x000000014171A628
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1413481E0(ProtoString_14132B2C0* text)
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

struct Object_141348180
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x18];
    ProtoString_14132B2C0* p38;       // 0x38
    ProtoString_14132B2C0* p40;       // 0x40
    char _unk0x48[0x8];
    ProtoString_14132B2C0* p50;       // 0x50
    char _unk0x58[0x10];
    ProtoString_14132B2C0* p68;       // 0x68
    ~Object_141348180();
};

// 0x00000001413481E0
Object_141348180::~Object_141348180()
{
    vptr = g_000000014171A628;
    DestroyString_1413481E0(p38);
    DestroyString_1413481E0(p40);
    DestroyString_1413481E0(p50);
    DestroyString_1413481E0(p68);
    if (nCapacity >= 0)
    {
        auto data = pData;
        sub_0000000140B3AC60()->Free(data);
    }
    vptr = g_000000014167F0C8;
}
