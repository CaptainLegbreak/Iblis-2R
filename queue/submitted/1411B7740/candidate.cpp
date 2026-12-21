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
inline void DestroyString_1411B7740(ProtoString_1413B9650* text)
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

struct Owned_1411B7740
{
    virtual void Destroy(unsigned int nFlags);
};


struct Message_1411B7740
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_1411B7740* pChild18;              // 0x18
    char pad20[0x08];
    ProtoString_1413B9650* p28;             // 0x28
    ProtoString_1413B9650* p30;             // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    char pad40[0x08];
    Owned_1411B7740* pChild48;              // 0x48
    ProtoString_1413B9650* p50;             // 0x50
    ProtoString_1413B9650* p58;             // 0x58

    void SharedDtor();
};

struct Message;
extern Message* default_instance_;   // 0x0000000141E0FAD0

// Generated message SharedDtor: frees the owned string fields, and the sub-messages unless this is the default instance.
// 0x00000001411B7740
void Message_1411B7740::SharedDtor()
{
    DestroyString_1411B7740(p28);
    DestroyString_1411B7740(p30);
    DestroyString_1411B7740(p38);
    DestroyString_1411B7740(p50);
    DestroyString_1411B7740(p58);
    if (this != reinterpret_cast<Message_1411B7740*>(default_instance_))
    {
        if (pChild18)
            pChild18->Destroy(1);
        if (pChild48)
            pChild48->Destroy(1);
    }
}
