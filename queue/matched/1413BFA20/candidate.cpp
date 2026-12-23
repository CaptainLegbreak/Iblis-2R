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

extern const char g_0000000141805898[];   // 0x0000000141805898
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

// The unknown-fields buffer: freed through the engine allocator unless the capacity is negative.
struct Unknown_1413BFA20
{
    void* pData;                            // 0x00
    long long nSize;                        // 0x08
    long long nCapacity;                    // 0x10

    void Destroy()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

// The base lite message: its destructor frees the unknown fields and leaves the base vtable.
struct Base_1413BFA20
{
    const void* pVtbl;                      // 0x00
    Unknown_1413BFA20 tUnknown;             // 0x08

    ~Base_1413BFA20()
    {
        tUnknown.Destroy();
        pVtbl = g_000000014176C5F0;
    }
};

class Child_1413BFA20
{
public:
    virtual void Delete(unsigned int nFlags);
};

struct Deletable_00000001413BE6B0 : Base_1413BFA20
{
    char aPad20[0x18];
    Child_1413BFA20* pChild38;              // 0x38
    Child_1413BFA20* pChild40;              // 0x40

    ~Deletable_00000001413BE6B0();
};
extern Deletable_00000001413BE6B0* TerrorZonesEnabledPerGameMode_default_instance_;   // 0x0000000141E10618
// iblis: differs the default instance, compared against this message

inline Deletable_00000001413BE6B0::~Deletable_00000001413BE6B0()
{
    if (this == TerrorZonesEnabledPerGameMode_default_instance_)
        pVtbl = g_0000000141805898;
    else
    {
        pVtbl = g_0000000141805898;
        if (pChild38)
            pChild38->Delete(1);
        if (pChild40)
            pChild40->Delete(1);
    }
}

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001413BFA20
Deletable_00000001413BE6B0* sub_00000001413BFA20(Deletable_00000001413BE6B0* pMessage, unsigned int nFlags)
{
    pMessage->~Deletable_00000001413BE6B0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
