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
extern void* g_00000001416E4830[];   // 0x00000001416E4830
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_14113A160(ProtoString_14132B2C0* text)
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

struct Message;
extern Message* g_0000000141D20920;   // 0x0000000141D20920
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Owned_14113A160
{
    virtual void Destroy(unsigned int nFlags);
};

struct Object_14113A100
{
    const void* vptr;
    char aMetadata[0x10];
    Owned_14113A160* pChild;
    ProtoString_14132B2C0* p20;       // 0x20
    ProtoString_14132B2C0* p28;       // 0x28
    ProtoString_14132B2C0* p30;       // 0x30
    ~Object_14113A100();
};

// 0x000000014113A160
Object_14113A100::~Object_14113A100()
{
    vptr = (const char*)g_00000001416E4830;
    DestroyString_14113A160(p20);
    DestroyString_14113A160(p28);
    DestroyString_14113A160(p30);
    if (this != reinterpret_cast<Object_14113A100*>(g_0000000141D20920) && pChild)
        pChild->Destroy(1);
    sub_0000000140A02FE0(aMetadata);
    vptr = g_000000014167F0C8;
}
