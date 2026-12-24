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

extern const char g_0000000141718878[];   // 0x0000000141718878
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8

// The unknown-fields buffer: freed through the engine allocator unless the capacity is negative.
struct Unknown_141331690
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

// The base lite message: its destructor frees the unknown fields and leaves the base vtable.
struct Base_141331690
{
    const void* pVtbl;                      // 0x00
    Unknown_141331690 tUnknown;             // 0x08

    ~Base_141331690()
    {
        tUnknown.Destroy();
        pVtbl = g_000000014167F0C8;
    }
};

class Child_141331690
{
public:
    virtual void Delete(unsigned int nFlags);
};

struct Deletable_0000000141330320 : Base_141331690
{
    char aPad20[0x18];
    Child_141331690* pChild38;              // 0x38
    Child_141331690* pChild40;              // 0x40

    ~Deletable_0000000141330320();
};
extern Deletable_0000000141330320* TerrorZonesEnabledPerGameMode_default_instance_;   // 0x0000000141D21418

inline Deletable_0000000141330320::~Deletable_0000000141330320()
{
    if (this == TerrorZonesEnabledPerGameMode_default_instance_)
        pVtbl = g_0000000141718878;
    else
    {
        pVtbl = g_0000000141718878;
        if (pChild38)
            pChild38->Delete(1);
        if (pChild40)
            pChild40->Delete(1);
    }
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x0000000141331690
Deletable_0000000141330320* sub_0000000141331690(Deletable_0000000141330320* pMessage, unsigned int nFlags)
{
    pMessage->~Deletable_0000000141330320();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
