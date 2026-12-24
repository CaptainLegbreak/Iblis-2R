#include "D2R/Allocator.h"
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A heap string: its storage goes back to the engine allocator unless the capacity is negative.
struct ProtoString_14132B2C0
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }

    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
extern const char g_00000001416FE0B8[];   // 0x00000001416FE0B8
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
struct SubMessage_1411F09C0
{
    virtual void* Delete(unsigned int nFlags);
};
struct Parent_1411F1B20;
extern Parent_1411F1B20* default_instance_;   // 0x0000000141D210A8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_1411F09C0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1411F09C0()
    {
        sub_0000000140A02FE0((void*)aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

// A generated message.
struct Message_1411F09C0 : Base_1411F09C0
{
    SubMessage_1411F09C0* p18;   // 0x18
    SubMessage_1411F09C0* p20;   // 0x20
    SubMessage_1411F09C0* p28;   // 0x28
    SubMessage_1411F09C0* p30;   // 0x30
    char aPad38[0x10];
    SubMessage_1411F09C0* p48;   // 0x48
    ProtoString_14132B2C0* p50;   // 0x50

    ~Message_1411F09C0()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (p50 != g_0000000141CFBD30)
        {
            pVtbl = g_00000001416FE0B8;
            delete p50;
        }
        else
            pVtbl = g_00000001416FE0B8;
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
// 0x00000001411F09C0
void sub_00000001411F09C0(Message_1411F09C0* pMessage)
{
    pMessage->~Message_1411F09C0();
}
