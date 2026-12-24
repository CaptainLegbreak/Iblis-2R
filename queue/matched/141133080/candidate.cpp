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

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_141133080(ProtoString_14132B2C0* text)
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

struct Owned_141133080
{
    virtual void Destroy(unsigned int nFlags);
};


struct Message_141133080
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_141133080* pChild18;              // 0x18
    char pad20[0x08];
    ProtoString_14132B2C0* p28;             // 0x28
    ProtoString_14132B2C0* p30;             // 0x30
    ProtoString_14132B2C0* p38;             // 0x38
    char pad40[0x08];
    Owned_141133080* pChild48;              // 0x48
    ProtoString_14132B2C0* p50;             // 0x50
    ProtoString_14132B2C0* p58;             // 0x58

    void SharedDtor();
};

struct Message;
extern Message* default_instance_;   // 0x0000000141D208B8

// Generated message SharedDtor: frees the owned string fields, and the sub-messages unless this is the default instance.
// 0x0000000141133080
void Message_141133080::SharedDtor()
{
    DestroyString_141133080(p28);
    DestroyString_141133080(p30);
    DestroyString_141133080(p38);
    DestroyString_141133080(p50);
    DestroyString_141133080(p58);
    if (this != reinterpret_cast<Message_141133080*>(default_instance_))
    {
        if (pChild18)
            pChild18->Destroy(1);
        if (pChild48)
            pChild48->Destroy(1);
    }
}
