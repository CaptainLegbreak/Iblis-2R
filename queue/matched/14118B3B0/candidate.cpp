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

struct SubMessage_14118B3B0
{
    virtual ~SubMessage_14118B3B0();
};

// A generated message.
struct Message_14118B3B0
{
    char ab00[0x18];                        // 0x00
    ProtoString_1413B9650* p18;             // 0x18
    ProtoString_1413B9650* p20;             // 0x20
    ProtoString_1413B9650* p28;             // 0x28
    ProtoString_1413B9650* p30;             // 0x30
    ProtoString_1413B9650* p38;             // 0x38
    ProtoString_1413B9650* p40;             // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    char ab50[0x10];                        // 0x50
    SubMessage_14118B3B0* p60;              // 0x60

    static Message_14118B3B0* default_instance_;   // 0x0000000141E0F820

    void SharedDtor();
};

// The generated SharedDtor: frees the strings that are not the shared empty one, then the sub-message.
// 0x000000014118B3B0
void Message_14118B3B0::SharedDtor()
{
    if (p18 != g_0000000141DEAF58)
        delete p18;
    if (p20 != g_0000000141DEAF58)
        delete p20;
    if (p28 != g_0000000141DEAF58)
        delete p28;
    if (p30 != g_0000000141DEAF58)
        delete p30;
    if (p38 != g_0000000141DEAF58)
        delete p38;
    if (p40 != g_0000000141DEAF58)
        delete p40;
    if (p48 != g_0000000141DEAF58)
        delete p48;
    if (this != default_instance_)
        delete p60;
}
