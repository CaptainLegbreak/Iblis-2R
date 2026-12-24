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
extern void* g_0000000141808468[];   // 0x0000000141808468
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1413EA5E0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Message_1413EAA70;
extern Message_1413EAA70* CharacterTemplateRequest_default_instance_;   // 0x0000000141E107F0

// The base message: its destructor leaves the base vtable.
struct Base_1413EA5E0
{
    const void* pVtbl;   // 0x00

    ~Base_1413EA5E0()
    {
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1413EA5E0 : Base_1413EA5E0
{
    ProtoString_1413B9650 tUnknownFields;   // 0x08
    char aBuffer20[0x10];                   // 0x20
    char aPad30[0x8];
    SubMessage_1413EA5E0* p38;   // 0x38
    ProtoString_1413B9650* p40;   // 0x40

    ~Message_1413EA5E0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p40 != g_0000000141DEAF58)
        {
            pVtbl = g_0000000141808468;
            delete p40;
        }
        else
            pVtbl = g_0000000141808468;
        if ((void*)this != (void*)CharacterTemplateRequest_default_instance_)
        {
            if (p38)
                p38->Delete(1);
        }
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001413EA5E0
Message_1413EA5E0* sub_00000001413EA5E0(Message_1413EA5E0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1413EA5E0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
