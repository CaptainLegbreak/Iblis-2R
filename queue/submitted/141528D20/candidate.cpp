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

// A generated submessage, destroyed through its scalar deleting destructor.
struct SubMessage_141528D20
{
    virtual ~SubMessage_141528D20();
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_00000001418218A8[];   // 0x00000001418218A8
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct IProvider;
// the default instance
extern IProvider* default_instance_;   // 0x0000000141E113C0

// A generated message with 3 string fields and 4 submessages.
struct Message_141528D20
{
    const void* pVtbl;   // 0x00
    char* pUnknownData;   // 0x08
    long long nUnknownSize;   // 0x10
    long long nUnknownCapacity;   // 0x18
    char aPad20[0x18];   // 0x20
    ProtoString_1413B9650* pString38;   // 0x38
    ProtoString_1413B9650* pString40;   // 0x40
    ProtoString_1413B9650* pString48;   // 0x48
    char aPad50[0x40];   // 0x50
    SubMessage_141528D20* pMessage90;   // 0x90
    char aPad98[0x8];   // 0x98
    SubMessage_141528D20* pMessageA0;   // 0xA0
    SubMessage_141528D20* pMessageA8;   // 0xA8
    SubMessage_141528D20* pMessageB0;   // 0xB0

    ~Message_141528D20();
};

// 0x0000000141528D20
Message_141528D20::~Message_141528D20()
{
    pVtbl = g_00000001418218A8;
    if (pString38 != g_0000000141DEAF58)
        delete pString38;
    if (pString40 != g_0000000141DEAF58)
        delete pString40;
    if (pString48 != g_0000000141DEAF58)
        delete pString48;
    if (reinterpret_cast<IProvider*>(this) != default_instance_)
    {
        delete pMessage90;
        delete pMessageA0;
        delete pMessageA8;
        delete pMessageB0;
    }
    if (nUnknownCapacity >= 0)
    {
        void* pMemory = pUnknownData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pVtbl = g_000000014176C5F0;
}
