#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern void* g_0000000141821668[];   // 0x0000000141821668
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141526D50(ProtoString_1413B9650* text)
{
    if (text != g_0000000141DEAF58 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}

struct Owned_141526D50
{
    virtual void Destroy(unsigned int nFlags);
};
struct Object_0000000141526320;
extern Object_0000000141526320* TcpQualitySample_default_instance_;   // 0x0000000141E113A8

struct Message_141526D50
{
    const void* vptr;                  // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x18];
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
    char _unk0x50[0x28];
    Owned_141526D50* p78;
    Owned_141526D50* p80;
};

// Destroy the strings and release the message if requested.
// 0x0000000141526D50
Message_141526D50* sub_0000000141526D50(Message_141526D50* pThis, unsigned int nFlags)
{
    pThis->vptr = g_0000000141821668;
    DestroyString_141526D50(pThis->p38);
    DestroyString_141526D50(pThis->p40);
    DestroyString_141526D50(pThis->p48);
    if (pThis != reinterpret_cast<Message_141526D50*>((void*)TcpQualitySample_default_instance_))
    {
        if (pThis->p78)
            pThis->p78->Destroy(1);
        if (pThis->p80)
            pThis->p80->Destroy(1);
    }
    if (pThis->nCapacity >= 0)
    {
        auto data = pThis->pData;
        sub_0000000140BB4BD0()->Free(data);
    }
    pThis->vptr = g_000000014176C5F0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
