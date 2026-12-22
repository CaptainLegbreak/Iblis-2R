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
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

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

struct SubMessage_14117C750
{
    virtual ~SubMessage_14117C750();
};

// A generated message.
struct Message_14117C750
{
    char ab00[0x30];                        // 0x00
    ProtoString_1413B9650* p30;             // 0x30
    char ab38[8];                           // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    char ab50[8];                           // 0x50
    ProtoString_1413B9650* p58;             // 0x58
    char ab60[8];                           // 0x60
    ProtoString_1413B9650* p68;             // 0x68
    ProtoString_1413B9650* p70;             // 0x70
    SubMessage_14117C750* p78;              // 0x78

    static Message_14117C750* default_instance_;   // 0x0000000141E0F908

    void SharedDtor();
};


// The generated SharedDtor: frees the strings that are not the shared empty one, then the sub-message.
// 0x000000014117C750
void Message_14117C750::SharedDtor()
{
    if (p30 != g_0000000141DEAF58)
        delete p30;
    if (p40 != g_0000000141DEAF58)
        delete p40;
    if (p48 != g_0000000141DEAF58)
        delete p48;
    if (p58 != g_0000000141DEAF58)
        delete p58;
    if (p68 != g_0000000141DEAF58)
        delete p68;
    if (p70 != g_0000000141DEAF58)
        delete p70;
    if (this != default_instance_)
        delete p78;
}
