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
extern const char g_0000000141752838[];   // 0x0000000141752838
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_14075EE60
{
    virtual void* Delete(unsigned int nFlags);
};
struct Deletable_000000014075D8C0;
extern Deletable_000000014075D8C0* default_instance_;   // 0x0000000141DDCED8
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_14075EE60
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_14075EE60()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_14075EE60 : Base_14075EE60
{
    ProtoString_1413B9650* p18;   // 0x18
    char a20[8];   // 0x20
    char aPad28[0x18];
    SubMessage_14075EE60* p40;   // 0x40
    SubMessage_14075EE60* p48;   // 0x48
    SubMessage_14075EE60* p50;   // 0x50

    ~Message_14075EE60()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p18 != g_0000000141DEAF58)
        {
            pVtbl = g_0000000141752838;
            delete p18;
        }
        else
            pVtbl = g_0000000141752838;
        if ((void*)this != (void*)default_instance_)
        {
            if (p40)
                p40->Delete(1);
            if (p48)
                p48->Delete(1);
            if (p50)
                p50->Delete(1);
        }
        sub_0000000140724520((Array_140724520*)a20);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x000000014075EE60
Message_14075EE60* sub_000000014075EE60(Message_14075EE60* pMessage, unsigned int nFlags)
{
    pMessage->~Message_14075EE60();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
