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
extern const char g_00000001417EB3C0[];   // 0x00000001417EB3C0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_141277C20
{
    virtual void* Delete(unsigned int nFlags);
};
struct Defaults_141278670;
extern Defaults_141278670* default_instance_;   // 0x0000000141E10290
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_141277C20
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141277C20()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_141277C20 : Base_141277C20
{
    char aPad18[0x8];
    ProtoString_1413B9650* p20;   // 0x20
    SubMessage_141277C20* p28;   // 0x28
    ProtoString_1413B9650* p30;   // 0x30

    ~Message_141277C20()
    {
        pVtbl = g_00000001417EB3C0;
        if (p20 != g_0000000141DEAF58)
            delete p20;
        if (p30 != g_0000000141DEAF58)
            delete p30;
        if ((void*)this != (void*)default_instance_)
        {
            if (p28)
                p28->Delete(1);
        }
    }
};

// The destructor.
// 0x0000000141277C20
void sub_0000000141277C20(Message_141277C20* pMessage)
{
    pMessage->~Message_141277C20();
}
