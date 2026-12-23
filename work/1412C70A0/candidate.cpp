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

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1412C70A0(ProtoString_1413B9650* text)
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

struct Message;
struct Deletable_0000000141252C90;
extern Deletable_0000000141252C90* Notification_default_instance_;   // 0x0000000141E10148

struct Owned_1412C70A0
{
    virtual void Destroy(unsigned int nFlags);
};

struct Object_1412C70A0
{
    char unk0x00[0x18];
    Owned_1412C70A0* p18;             // 0x18
    Owned_1412C70A0* p20;             // 0x20
    ProtoString_1413B9650* p28;       // 0x28
    char unk0x30[0x48 - 0x30];
    Owned_1412C70A0* p48;             // 0x48
    Owned_1412C70A0* p50;             // 0x50
    ProtoString_1413B9650* p58;       // 0x58
    ProtoString_1413B9650* p60;       // 0x60
    Owned_1412C70A0* p68;             // 0x68

    void SharedDtor();
};

// protobuf's generated SharedDtor: destroys the strings that aren't the shared empty one, and, unless this is the default
// instance, the messages it owns.
// 0x00000001412C70A0
void Object_1412C70A0::SharedDtor()
{
    DestroyString_1412C70A0(p28);
    DestroyString_1412C70A0(p58);
    DestroyString_1412C70A0(p60);
    if (this != reinterpret_cast<Object_1412C70A0*>(Notification_default_instance_))
    {
        if (p18)
            p18->Destroy(1);
        if (p20)
            p20->Destroy(1);
        if (p48)
            p48->Destroy(1);
        if (p50)
            p50->Destroy(1);
        if (p68)
            p68->Destroy(1);
    }
}
// attempt 2
