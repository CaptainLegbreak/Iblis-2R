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
extern const char g_000000014180BAB8[];   // 0x000000014180BAB8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141407920(ProtoString_1413B9650* text)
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

struct Element_140724520
{
    virtual void Destroy(unsigned int nFlags);
};

struct Array_140724520
{
    Element_140724520** ppData;             // 0x00
    int nSize;                              // 0x08
    int nCount;                             // 0x0C
};

void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Message_141407920
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char _unk0x20[0x20];
    ProtoString_1413B9650* p40;       // 0x40
    char _unk0x48[8];
    Array_140724520 tItems;
    char _unk0x60[8];
    ProtoString_1413B9650* p68;       // 0x68
    char _unk0x70[0x8];
    ProtoString_1413B9650* p78;       // 0x78
};

// Destroy the strings and release the message if requested.
// 0x0000000141407920
Message_141407920* sub_0000000141407920(Message_141407920* pThis, unsigned int nFlags)
{
    pThis->vptr = g_000000014180BAB8;
    DestroyString_141407920(pThis->p40);
    DestroyString_141407920(pThis->p68);
    DestroyString_141407920(pThis->p78);
    sub_0000000140724520(&pThis->tItems);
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
