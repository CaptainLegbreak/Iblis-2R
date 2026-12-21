#include "D2R/Allocator.h"
#include <cstring>

struct MessageBase_141426180
{
    virtual void Slot0() = 0;
    MessageBase_141426180();   // 0x0000000141426720
    // iblis: differs the entry is the base constructor called on the in-place message.
};

struct Message_141426180 : MessageBase_141426180
{
    void Slot0() override;   // 0x0000000141386840
    virtual void Slot1();   // 0x0000000141426B10
    virtual void Slot2();   // 0x00000001414268A0
    virtual void Slot3();   // 0x00000001413D2B90
    virtual void Slot4();   // 0x00000001413FAB40
    virtual void Slot5();   // 0x0000000140A7D8C0
    virtual void Slot6();   // 0x0000000141426900
    virtual void Slot7();   // 0x00000001413D2BF0
    virtual void Slot8();   // 0x00000001413D2EC0
    virtual void Slot9();   // 0x00000001413D2E60
    virtual void Slot10();   // 0x0000000140A7DFF0
    virtual void Slot11();   // 0x0000000140C2B570
    unsigned char aFields[0x40];
};

struct __declspec(novtable) RefBase_141426180
{
    virtual void Slot0() = 0;
    volatile long nUses;
    volatile long nWeaks;

    RefBase_141426180() : nUses(1), nWeaks(1) {}
};

struct RefCount_141426180 : RefBase_141426180
{
    virtual void Slot0();   // 0x00000001400784A0
    virtual void Slot1();   // 0x0000000140087430
    virtual void Slot2();   // 0x0000000140087420
    virtual void Slot3();   // 0x0000000140087400

    unsigned char aStorage[0x48];

    static void* operator new(size_t, void* pWhere) noexcept { return pWhere; }

    RefCount_141426180()
    {
        memset(aStorage, 0, sizeof(aStorage));
        new (aStorage) Message_141426180;
    }
};

struct SharedPtr_141426180
{
    Message_141426180* pObject;
    RefCount_141426180* pRep;
};

// Construct the message in the same allocation as its shared reference counts.
// 0x0000000141426180
SharedPtr_141426180 sub_0000000141426180()
{
    void* pMemory = GetAllocator()->Allocate(sizeof(RefCount_141426180), 0x10);
    RefCount_141426180* pRep = new (pMemory) RefCount_141426180;
    SharedPtr_141426180 tResult;
    tResult.pRep = pRep;
    tResult.pObject = reinterpret_cast<Message_141426180*>(pRep->aStorage);
    return tResult;
}
