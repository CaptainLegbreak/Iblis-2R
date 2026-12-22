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
extern char g_00000001417CCDF8[];   // 0x00000001417CCDF8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141197790(ProtoString_1413B9650* text)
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

struct Owned_141197790
{
    virtual void Destroy(unsigned int nFlags);
};
struct Deletable_0000000141197260;
extern Deletable_0000000141197260* Variant_default_instance_;   // 0x0000000141E0F990
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Object_141197730
{
    const void* vptr;                  // 0x00
    char aMetadata[0x10];
    char _unk0x18[0x10];
    ProtoString_1413B9650* p28;
    ProtoString_1413B9650* p30;
    ProtoString_1413B9650* p38;
    ProtoString_1413B9650* p40;
    char _unk0x48[0x8];
    Owned_141197790* p50;
    ~Object_141197730();
};

// 0x0000000141197790
Object_141197730::~Object_141197730()
{
    vptr = g_00000001417CCDF8;
    DestroyString_141197790(p28);
    DestroyString_141197790(p30);
    DestroyString_141197790(p38);
    DestroyString_141197790(p40);
    if (this != reinterpret_cast<Object_141197730*>(Variant_default_instance_))
    {
        if (p50)
            p50->Destroy(1);
    }
    sub_0000000140A7CCF0(aMetadata);
    vptr = g_000000014176C5F0;
}
