// Ported by tools/clone_port.py from the verified 0x000000014113AD90 (Message_14113BC30::~Message_14113BC30): the same code once relocations are masked.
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
extern const char g_00000001416E4E38[];   // 0x00000001416E4E38
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

// The base message: its destructor leaves the base vtable.
struct Base_14113AD90
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_14113AD90()
    {
        sub_0000000140A02FE0(aMetadata);
        pVtbl = g_000000014167F0C8;
    }
};

struct Owned_14113AD90
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message with an owned submessage and one string field.
struct Message_14113BC30 : Base_14113AD90
{
    Owned_14113AD90* pOwned;                // 0x18
    ProtoString_14132B2C0* pString20;       // 0x20

    ~Message_14113BC30();
};
extern Message_14113BC30* g_0000000141D20888;   // 0x0000000141D20888
// iblis: differs the default instance of this message, compared with the object being destroyed

// Deletes the string unless it is the shared empty one, and the owned submessage unless this is the default instance.
// 0x000000014113B720
Message_14113BC30::~Message_14113BC30()
{
    // non-original: the class's vtable store, written once per branch so it stays after the first string check
    if (pString20 != g_0000000141CFBD30)
    {
        pVtbl = g_00000001416E4E38;
        delete pString20;
    }
    else
        pVtbl = g_00000001416E4E38;
    if (this != g_0000000141D20888 && pOwned)
        pOwned->DeletingDestructor(1);
}
