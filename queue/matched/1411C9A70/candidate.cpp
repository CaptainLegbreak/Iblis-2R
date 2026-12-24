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
extern const char g_00000001416F8190[];   // 0x00000001416F8190
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_1406A49B0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1406A49B0()
    {
        sub_0000000140A02FE0(aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct SubMessage_1411C9A70
{
    virtual void* DeletingDestructor(unsigned int nFlags);
};

struct Deletable_00000001406A4420;
extern Deletable_00000001406A4420* Notification_default_instance_;   // 0x0000000141D20ED8

// A generated message with a string field, two sub-messages and a repeated field.
struct Deletable_00000001406A4420 : Base_1406A49B0
{
    ProtoString_14132B2C0* pString18;           // 0x18
    SubMessage_1411C9A70* pMessage20;           // 0x20
    SubMessage_1411C9A70* pMessage28;           // 0x28
    char aRepeated30[0x18];                     // 0x30

    ~Deletable_00000001406A4420()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString18 != g_0000000141CFBD30)
        {
            pVtbl = g_00000001416F8190;
            if (pString18)
                delete pString18;
        }
        else
            pVtbl = g_00000001416F8190;
        if (this != Notification_default_instance_)
        {
            if (pMessage20)
                pMessage20->DeletingDestructor(1);
            if (pMessage28)
                pMessage28->DeletingDestructor(1);
        }
        sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(aRepeated30));
    }
};

// 0x00000001411C9A70
void sub_00000001411C9A70(Deletable_00000001406A4420* pMessage)
{
    pMessage->~Deletable_00000001406A4420();
}
