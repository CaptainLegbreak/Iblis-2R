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
inline void DestroyString_1411CBAB0(ProtoString_1413B9650* text)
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

struct Owned_1411CBAB0
{
    virtual void Destroy(unsigned int nFlags);
};


struct Message_1411CBAB0
{
    const void* vptr;                       // 0x00
    char aMetadata[0x10];                   // 0x08
    Owned_1411CBAB0* pChild18;              // 0x18
    char pad20[0x40 - 0x20];
    ProtoString_1413B9650* p40;             // 0x40
    char pad48[0x58 - 0x48];
    ProtoString_1413B9650* p58;             // 0x58
    ProtoString_1413B9650* p60;             // 0x60
    ProtoString_1413B9650* p68;             // 0x68
    ProtoString_1413B9650* p70;             // 0x70
    void SharedDtor();
};

struct Message_1411CCED0;
extern Message_1411CCED0* default_instance_;   // 0x0000000141E0FBA0

// Generated message SharedDtor: frees the owned string fields, and the sub-message unless this is the default instance.
// 0x00000001411CBAB0
void Message_1411CBAB0::SharedDtor()
{
    DestroyString_1411CBAB0(p40);
    DestroyString_1411CBAB0(p58);
    DestroyString_1411CBAB0(p60);
    DestroyString_1411CBAB0(p68);
    DestroyString_1411CBAB0(p70);
    if (this != reinterpret_cast<Message_1411CBAB0*>(default_instance_))
    {
        if (pChild18)
            pChild18->Destroy(1);
    }
}
