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

struct SubMessage_1413C8870
{
    virtual ~SubMessage_1413C8870();
};

// A generated message.
struct Message_1413C8870
{
    char ab00[0x38];                        // 0x00
    ProtoString_1413B9650* p38;             // 0x38
    SubMessage_1413C8870* p40;              // 0x40
    ProtoString_1413B9650* p48;             // 0x48
    char ab50[0x8];                         // 0x50
    ProtoString_1413B9650* p58;             // 0x58
    char ab60[0x20];                        // 0x60
    ProtoString_1413B9650* p80;             // 0x80
    ProtoString_1413B9650* p88;             // 0x88
    ProtoString_1413B9650* p90;             // 0x90
    ProtoString_1413B9650* p98;             // 0x98

    static Message_1413C8870* default_instance_;   // 0x0000000141E106C0

    void SharedDtor();
};

// The generated SharedDtor: frees the strings that are not the shared empty one, then the sub-message.
// 0x00000001413C8870
void Message_1413C8870::SharedDtor()
{
    if (p38 != g_0000000141DEAF58)
        delete p38;
    if (p48 != g_0000000141DEAF58)
        delete p48;
    if (p58 != g_0000000141DEAF58)
        delete p58;
    if (p80 != g_0000000141DEAF58)
        delete p80;
    if (p88 != g_0000000141DEAF58)
        delete p88;
    if (p90 != g_0000000141DEAF58)
        delete p90;
    if (p98 != g_0000000141DEAF58)
        delete p98;
    if (this != default_instance_)
        delete p40;
}
