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
extern const char g_00000001417EB778[];   // 0x00000001417EB778
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
struct SubMessage_141275360
{
    virtual void* Delete(unsigned int nFlags);
};
struct Parent_1412764C0;
extern Parent_1412764C0* default_instance_;   // 0x0000000141E10278
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_141275360
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_141275360()
    {
        sub_0000000140A7CCF0((void*)aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// A generated message.
struct Message_141275360 : Base_141275360
{
    SubMessage_141275360* p18;   // 0x18
    SubMessage_141275360* p20;   // 0x20
    SubMessage_141275360* p28;   // 0x28
    SubMessage_141275360* p30;   // 0x30
    char aPad38[0x10];
    SubMessage_141275360* p48;   // 0x48
    ProtoString_1413B9650* p50;   // 0x50

    ~Message_141275360()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p50 != g_0000000141DEAF58)
        {
            pVtbl = g_00000001417EB778;
            delete p50;
        }
        else
            pVtbl = g_00000001417EB778;
        if ((void*)this != (void*)default_instance_)
        {
            if (p18)
                p18->Delete(1);
            if (p20)
                p20->Delete(1);
            if (p28)
                p28->Delete(1);
            if (p30)
                p30->Delete(1);
            if (p48)
                p48->Delete(1);
        }
    }
};

// The destructor.
// 0x0000000141275360
void sub_0000000141275360(Message_141275360* pMessage)
{
    pMessage->~Message_141275360();
}
