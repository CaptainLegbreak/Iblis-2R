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
extern const char g_0000000141805308[];   // 0x0000000141805308
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1413B8500(ProtoString_1413B9650* text)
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

struct String_140746DE0;
struct Array_140746DE0
{
    String_140746DE0** ppData;
    int nCapacity;
    int nCount;
    ~Array_140746DE0();   // 0x0000000140746DE0
};

struct Base_1413B8500
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18

    ~Base_1413B8500()
    {
        if (nCapacity >= 0)
        {
            auto data = pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        vptr = g_000000014176C5F0;
    }
};

struct Object_1413B84A0 : Base_1413B8500
{
    char _unk0x20[0x18];
    ProtoString_1413B9650* p38;       // 0x38
    ProtoString_1413B9650* p40;       // 0x40
    ProtoString_1413B9650* p48;       // 0x48
    char _unk0x50[0x8];
    ProtoString_1413B9650* p58;       // 0x58
    Array_140746DE0 tFirst;
    char _unk0x70[8];
    Array_140746DE0 tSecond;
    ~Object_1413B84A0();
};

// 0x00000001413B8500
Object_1413B84A0::~Object_1413B84A0()
{
    vptr = g_0000000141805308;
    DestroyString_1413B8500(p38);
    DestroyString_1413B8500(p40);
    DestroyString_1413B8500(p48);
    DestroyString_1413B8500(p58);
}
