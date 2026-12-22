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
extern const char g_00000001417CED68[];   // 0x00000001417CED68
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1411A06D0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Settings_1411A1450;
extern Settings_1411A1450* default_instance_;   // 0x0000000141E0FA20
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1411A06D0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1411A06D0()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1411A06D0 : Base_1411A06D0
{
    SubMessage_1411A06D0* p18;   // 0x18
    ProtoString_1413B9650* p20;   // 0x20
    char a28[8];   // 0x28
    char aPad30[0x10];
    SubMessage_1411A06D0* p40;   // 0x40

    ~Message_1411A06D0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p20 != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417CED68;
            delete p20;
        }
        else
            pVtbl = g_00000001417CED68;
        if ((void*)this != (void*)default_instance_)
        {
            if (p18)
                p18->Delete(1);
            if (p40)
                p40->Delete(1);
        }
        sub_0000000140724520((Array_140724520*)a28);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001411A06D0
Message_1411A06D0* sub_00000001411A06D0(Message_1411A06D0* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1411A06D0();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
