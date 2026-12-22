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
extern const char g_0000000141820988[];   // 0x0000000141820988
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141514610(ProtoString_1413B9650* text)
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

struct Owned_141514610
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_00000001415115F0;
extern Deletable_00000001415115F0* Context_ProgramInfo_default_instance_;   // 0x0000000141E11300

struct Message_141514610
{
    const void* vptr;                  // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x18];
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    ProtoString_1413B9650* p48;
    Owned_141514610* p50;
    Owned_141514610* p58;
};

// Destroy the strings and release the message if requested.
// 0x0000000141514610
Message_141514610* sub_0000000141514610(Message_141514610* pThis, unsigned int nFlags)
{
    pThis->vptr = g_0000000141820988;
    DestroyString_141514610(pThis->p38);
    DestroyString_141514610(pThis->p40);
    DestroyString_141514610(pThis->p48);
    if (pThis != reinterpret_cast<Message_141514610*>(Context_ProgramInfo_default_instance_))
    {
        if (pThis->p50)
            pThis->p50->Destroy(1);
        if (pThis->p58)
            pThis->p58->Destroy(1);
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
