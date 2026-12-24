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
extern void* g_00000001417349C0[];   // 0x00000001417349C0
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141498710(ProtoString_14132B2C0* text)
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

struct Owned_141498710
{
    virtual void Destroy(unsigned int nFlags);
};
struct Object_0000000141497CE0;
extern Object_0000000141497CE0* TcpQualitySample_default_instance_;   // 0x0000000141D22198

struct Message_141498710
{
    const void* vptr;                  // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x18];
    ProtoString_14132B2C0* p38;
    ProtoString_14132B2C0* p40;
    ProtoString_14132B2C0* p48;
    char _unk0x50[0x28];
    Owned_141498710* p78;
    Owned_141498710* p80;
};

// Destroy the strings and release the message if requested.
// 0x0000000141498710
Message_141498710* sub_0000000141498710(Message_141498710* pThis, unsigned int nFlags)
{
    pThis->vptr = g_00000001417349C0;
    DestroyString_141498710(pThis->p38);
    DestroyString_141498710(pThis->p40);
    DestroyString_141498710(pThis->p48);
    if (pThis != reinterpret_cast<Message_141498710*>((void*)TcpQualitySample_default_instance_))
    {
        if (pThis->p78)
            pThis->p78->Destroy(1);
        if (pThis->p80)
            pThis->p80->Destroy(1);
    }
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
