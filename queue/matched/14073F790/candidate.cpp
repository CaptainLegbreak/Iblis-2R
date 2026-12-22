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
extern const char g_000000014174E9F0[];   // 0x000000014174E9F0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_14073F790(ProtoString_1413B9650* text)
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

struct Owned_14073F790
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_000000014073EA00;
extern Deletable_000000014073EA00* GameContext_default_instance_;   // 0x0000000141DDCE18
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Object_14073F730
{
    const void* vptr;                  // 0x00
    char aMetadata[0x10];
    ProtoString_1413B9650* p18;
    ProtoString_1413B9650* p20;
    char _unk0x28[0x8];
    ProtoString_1413B9650* p30;
    Owned_14073F790* p38;
    char _unk0x40[0x8];
    ProtoString_1413B9650* p48;
    ~Object_14073F730();
};

// 0x000000014073F790
Object_14073F730::~Object_14073F730()
{
    vptr = g_000000014174E9F0;
    DestroyString_14073F790(p18);
    DestroyString_14073F790(p20);
    DestroyString_14073F790(p30);
    DestroyString_14073F790(p48);
    if (this != reinterpret_cast<Object_14073F730*>(GameContext_default_instance_))
    {
        if (p38)
            p38->Destroy(1);
    }
    sub_0000000140A7CCF0(aMetadata);
    vptr = g_000000014176C5F0;
}
