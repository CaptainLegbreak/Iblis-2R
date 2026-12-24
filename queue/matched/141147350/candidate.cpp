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
inline void DestroyString_141147350(ProtoString_14132B2C0* text)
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

struct Owned_141147350
{
    virtual void Destroy(unsigned int nFlags);
};


struct Message_141147350
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_141147350* pChild18;              // 0x18
    char pad20[0x40 - 0x20];
    ProtoString_14132B2C0* p40;             // 0x40
    char pad48[0x58 - 0x48];
    ProtoString_14132B2C0* p58;             // 0x58
    ProtoString_14132B2C0* p60;             // 0x60
    ProtoString_14132B2C0* p68;             // 0x68
    ProtoString_14132B2C0* p70;             // 0x70
    void SharedDtor();
};

struct Message_141148770;
extern Message_141148770* default_instance_;   // 0x0000000141D20978

// Generated message SharedDtor: frees the owned string fields, and the sub-message unless this is the default instance.
// 0x0000000141147350
void Message_141147350::SharedDtor()
{
    DestroyString_141147350(p40);
    DestroyString_141147350(p58);
    DestroyString_141147350(p60);
    DestroyString_141147350(p68);
    DestroyString_141147350(p70);
    if (this != reinterpret_cast<Message_141147350*>(default_instance_))
    {
        if (pChild18)
            pChild18->Destroy(1);
    }
}
