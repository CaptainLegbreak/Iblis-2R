#include "D2R/Allocator.h"
#include <cstring>

struct MessageBase_141397360
{
    virtual void Destroy() = 0;
    MessageBase_141397360();   // 0x00000001413978F0
    // iblis: differs the entry is the base constructor called on the in-place message.
};

struct Message_141397360 : MessageBase_141397360
{
    void Destroy() override;   // 0x00000001412F7B90
    virtual void Slot1();   // 0x0000000141397CE0
    virtual void Slot2();   // 0x0000000141397A70
    virtual void Slot3();   // 0x00000001413443C0
    virtual void Slot4();   // 0x000000014136BD40
    virtual void Slot5();   // 0x0000000140A03B30
    virtual void Slot6();   // 0x0000000141397AD0
    virtual void Slot7();   // 0x0000000141344420
    virtual void ByteSize();   // 0x00000001413446F0
    virtual void Slot9();   // 0x0000000141344690
    virtual void Slot10();   // 0x0000000140A04260
    virtual void Slot11();   // 0x0000000140BB0680
    unsigned char aFields[0x40];
};

struct __declspec(novtable) RefBase_141397360
{
    virtual void Destroy() = 0;
    volatile long nUses;
    volatile long nWeaks;

    RefBase_141397360() : nUses(1), nWeaks(1) {}
};

struct RefCount_141397360 : RefBase_141397360
{
    virtual void Destroy();   // 0x000000014006E660
    virtual void Slot1();   // 0x0000000140078600
    virtual void Slot2();   // 0x00000001400785F0
    virtual void Slot3();   // 0x00000001400785D0

    unsigned char aStorage[0x48];

    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    RefCount_141397360()
    {
        memset(aStorage, 0, sizeof(aStorage));
        new (aStorage) Message_141397360;
    }
};

struct SharedPtr_141397360
{
    Message_141397360* pObject;
    RefCount_141397360* pRep;
};

// Construct the message in the same allocation as its shared reference counts.
// 0x0000000141397360
SharedPtr_141397360 sub_0000000141397360()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCount_141397360), 0x10);
    RefCount_141397360* pRep = new (pMemory) RefCount_141397360;
    SharedPtr_141397360 tResult;
    tResult.pRep = pRep;
    tResult.pObject = reinterpret_cast<Message_141397360*>(pRep->aStorage);
    return tResult;
}
