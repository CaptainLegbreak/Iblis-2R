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
extern void* g_00000001417DC668[];   // 0x00000001417DC668
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1412045D0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Deletable_0000000141202AD0;
extern Deletable_0000000141202AD0* default_instance_;   // 0x0000000141E0FE38
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1412045D0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1412045D0()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1412045D0 : Base_1412045D0
{
    SubMessage_1412045D0* p18;   // 0x18
    SubMessage_1412045D0* p20;   // 0x20
    ProtoString_1413B9650* p28;   // 0x28

    ~Message_1412045D0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p28 != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417DC668;
            delete p28;
        }
        else
            pVtbl = g_00000001417DC668;
        if ((void*)this != (void*)default_instance_)
        {
            if (p18)
                p18->Delete(1);
            if (p20)
                p20->Delete(1);
        }
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001412045D0
Message_1412045D0* sub_00000001412045D0(Message_1412045D0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1412045D0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
