// Ported by tools/clone_port.py from the verified 0x00000001411BF450 (Message_1411C1A70::~Message_1411C1A70): the same code once relocations are masked.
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
extern const char g_00000001417D17F0[];   // 0x00000001417D17F0
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

// The base message: its destructor leaves the base vtable.
struct Base_1411BF450
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1411BF450()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct Owned_1411BF450
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};

// A generated message with an owned submessage and one string field.
struct Message_1411C1A70 : Base_1411BF450
{
    Owned_1411BF450* pOwned;                // 0x18
    ProtoString_1413B9650* pString20;       // 0x20

    ~Message_1411C1A70();
};
extern Message_1411C1A70* g_0000000141E0FAE0;   // 0x0000000141E0FAE0
// iblis: differs the default instance of this message, compared with the object being destroyed

// Deletes the string unless it is the shared empty one, and the owned submessage unless this is the default instance.
// 0x00000001411C1A70
Message_1411C1A70::~Message_1411C1A70()
{
    // non-original: the class's vtable store, written once per branch so it stays after the first string check
    if (pString20 != g_0000000141DEAF58)
    {
        pVtbl = g_00000001417D17F0;
        delete pString20;
    }
    else
        pVtbl = g_00000001417D17F0;
    if (this != g_0000000141E0FAE0 && pOwned)
        pOwned->DeletingDestructor(1);
}
