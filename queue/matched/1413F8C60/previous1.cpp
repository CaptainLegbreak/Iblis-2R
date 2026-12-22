#include "D2R/Allocator.h"
#include <cstring>

struct MessageBase_1413F8C60
{
    virtual void Slot0() = 0;
    MessageBase_1413F8C60();   // 0x0000000141420F10
    // iblis: differs the entry is the base constructor called on the in-place message.
};

struct Message_1413F8C60 : MessageBase_1413F8C60
{
    void Slot0() override;   // 0x00000001413F8370
    virtual void Slot1();   // 0x0000000141421370
    virtual void Slot2();   // 0x0000000141421090
    virtual void Slot3();   // 0x00000001413D2B90
    virtual void Slot4();   // 0x00000001413FAB40
    virtual void Slot5();   // 0x0000000140A7D8C0
    virtual void Slot6();   // 0x00000001414210F0
    virtual void Slot7();   // 0x00000001413D2BF0
    virtual void Slot8();   // 0x00000001413D2EC0
    virtual void Slot9();   // 0x00000001413D2E60
    virtual void Slot10();   // 0x0000000140A7DFF0
    virtual void Slot11();   // 0x0000000140C2B570
    unsigned char aFields[0x40];
};

struct __declspec(novtable) RefBase_1413F8C60
{
    virtual void Slot0() = 0;
    volatile long nUses;
    volatile long nWeaks;

    RefBase_1413F8C60() : nUses(1), nWeaks(1) {}
};

struct RefCount_1413F8C60 : RefBase_1413F8C60
{
    virtual void Slot0();   // 0x00000001400784A0
    virtual void Slot1();   // 0x0000000140087430
    virtual void Slot2();   // 0x0000000140087420
    virtual void Slot3();   // 0x0000000140087400

    unsigned char aStorage[0x48];

    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    RefCount_1413F8C60()
    {
        memset(aStorage, 0, sizeof(aStorage));
        new (aStorage) Message_1413F8C60;
    }
};

struct SharedPtr_1413F8C60
{
    Message_1413F8C60* pObject;
    RefCount_1413F8C60* pRep;
};

// Construct the message in the same allocation as its shared reference counts.
// 0x00000001413F8C60
SharedPtr_1413F8C60 sub_00000001413F8C60()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCount_1413F8C60), 0x10);
    RefCount_1413F8C60* pRep = new (pMemory) RefCount_1413F8C60;
    SharedPtr_1413F8C60 tResult;
    tResult.pRep = pRep;
    tResult.pObject = reinterpret_cast<Message_1413F8C60*>(pRep->aStorage);
    return tResult;
}
