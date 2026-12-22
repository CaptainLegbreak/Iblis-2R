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
extern const char g_00000001417F0D68[];   // 0x00000001417F0D68
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1412A0EC0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Msg_00000001412A2150;
extern Msg_00000001412A2150* default_instance_;   // 0x0000000141E10460
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1412A0EC0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1412A0EC0()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1412A0EC0 : Base_1412A0EC0
{
    SubMessage_1412A0EC0* p18;   // 0x18
    ProtoString_1413B9650* p20;   // 0x20
    char aPad28[0x10];
    SubMessage_1412A0EC0* p38;   // 0x38
    char aPad40[0x8];
    SubMessage_1412A0EC0* p48;   // 0x48
    char aPad50[0x8];
    ProtoString_1413B9650* p58;   // 0x58

    ~Message_1412A0EC0()
    {
        pVtbl = g_00000001417F0D68;
        if (p20 != g_0000000141DEAF58)
            delete p20;
        if (p58 != g_0000000141DEAF58)
            delete p58;
        if ((void*)this != (void*)default_instance_)
        {
            if (p18)
                p18->Delete(1);
            if (p38)
                p38->Delete(1);
            if (p48)
                p48->Delete(1);
        }
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001412A0EC0
Message_1412A0EC0* sub_00000001412A0EC0(Message_1412A0EC0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1412A0EC0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
