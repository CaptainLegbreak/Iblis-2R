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
extern const char g_00000001417F4E08[];   // 0x00000001417F4E08
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_1412B9F40
{
    virtual void* Delete(unsigned int nFlags);
};
struct Deletable_00000001412B9850;
extern Deletable_00000001412B9850* g_141E10518;   // 0x0000000141E10518
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1412B9F40
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1412B9F40()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_1412B9F40 : Base_1412B9F40
{
    SubMessage_1412B9F40* p18;   // 0x18
    ProtoString_1413B9650* p20;   // 0x20
    char a28[8];   // 0x28
    char aPad30[0x10];
    char a40[8];   // 0x40
    char aPad48[0x10];
    ProtoString_1413B9650* p58;   // 0x58

    ~Message_1412B9F40()
    {
        pVtbl = g_00000001417F4E08;
        if (p20 != g_0000000141DEAF58)
            delete p20;
        if (p58 != g_0000000141DEAF58)
            delete p58;
        if ((void*)this != (void*)g_141E10518)
        {
            if (p18)
                p18->Delete(1);
        }
        sub_0000000140724520((Array_140724520*)a40);
        sub_0000000140724520((Array_140724520*)a28);
    }
};

// The scalar deleting destructor: destroys the message and frees it when bit 0 of nFlags is set.
// 0x00000001412B9F40
Message_1412B9F40* sub_00000001412B9F40(Message_1412B9F40* pMessage, unsigned int nFlags)
{
    pMessage->~Message_1412B9F40();
    if (nFlags & 1)
    {
        GetAllocator()->Free(pMessage);
    }
    return pMessage;
}
