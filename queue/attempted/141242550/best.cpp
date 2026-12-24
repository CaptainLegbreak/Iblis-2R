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
inline void DestroyString_141242550(ProtoString_14132B2C0* text)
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
struct Deletable_00000001411CE2F0;
extern Deletable_00000001411CE2F0* Notification_default_instance_;   // 0x0000000141D20F18

struct Owned_141242550
{
    virtual void Destroy(unsigned int nFlags);
};

struct Object_141242550
{
    char unk0x00[0x18];
    Owned_141242550* p18;             // 0x18
    Owned_141242550* p20;             // 0x20
    ProtoString_14132B2C0* p28;       // 0x28
    char unk0x30[0x48 - 0x30];
    Owned_141242550* p48;             // 0x48
    Owned_141242550* p50;             // 0x50
    ProtoString_14132B2C0* p58;       // 0x58
    ProtoString_14132B2C0* p60;       // 0x60
    Owned_141242550* p68;             // 0x68

    void SharedDtor();
};

// protobuf's generated SharedDtor: destroys the strings that aren't the shared empty one, and, unless this is the default
// instance, the messages it owns.
// 0x0000000141242550
void Object_141242550::SharedDtor()
{
    DestroyString_141242550(p28);
    DestroyString_141242550(p58);
    DestroyString_141242550(p60);
    if (this != reinterpret_cast<Object_141242550*>(Notification_default_instance_))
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
