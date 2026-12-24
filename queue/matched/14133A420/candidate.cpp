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
    char* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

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

struct SubMessage_14133A420
{
    virtual ~SubMessage_14133A420();
};

// A generated message.
struct Message_14133A420
{
    char ab00[0x38];                        // 0x00
    ProtoString_14132B2C0* p38;             // 0x38
    SubMessage_14133A420* p40;              // 0x40
    ProtoString_14132B2C0* p48;             // 0x48
    char ab50[0x8];                         // 0x50
    ProtoString_14132B2C0* p58;             // 0x58
    char ab60[0x20];                        // 0x60
    ProtoString_14132B2C0* p80;             // 0x80
    ProtoString_14132B2C0* p88;             // 0x88
    ProtoString_14132B2C0* p90;             // 0x90
    ProtoString_14132B2C0* p98;             // 0x98

    static Message_14133A420* default_instance_;   // 0x0000000141D214B0

    void SharedDtor();
};

// The generated SharedDtor: frees the strings that are not the shared empty one, then the sub-message.
// 0x000000014133A420
void Message_14133A420::SharedDtor()
{
    if (p38 != g_0000000141CFBD30)
        delete p38;
    if (p48 != g_0000000141CFBD30)
        delete p48;
    if (p58 != g_0000000141CFBD30)
        delete p58;
    if (p80 != g_0000000141CFBD30)
        delete p80;
    if (p88 != g_0000000141CFBD30)
        delete p88;
    if (p90 != g_0000000141CFBD30)
        delete p90;
    if (p98 != g_0000000141CFBD30)
        delete p98;
    if (this != default_instance_)
        delete p40;
}
