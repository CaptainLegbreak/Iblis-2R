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
struct SubMessage_141516840
{
    virtual ~SubMessage_141516840();
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
extern const char g_0000000141820868[];   // 0x0000000141820868
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0

struct Deletable_00000001415115F0
{
    virtual ~Deletable_00000001415115F0();
};
// the default instance
extern Deletable_00000001415115F0* Context_default_instance_;   // 0x0000000141E112F8

// A generated message with 2 string fields and 7 submessages.
struct Message_141516840
{
    const void* pVtbl;   // 0x00
    char* pUnknownData;   // 0x08
    long long nUnknownSize;   // 0x10
    long long nUnknownCapacity;   // 0x18
    char aPad20[0x18];   // 0x20
    SubMessage_141516840* pMessage38;   // 0x38
    char aPad40[0x10];   // 0x40
    SubMessage_141516840* pMessage50;   // 0x50
    SubMessage_141516840* pMessage58;   // 0x58
    ProtoString_1413B9650* pString60;   // 0x60
    char aPad68[0x10];   // 0x68
    ProtoString_1413B9650* pString78;   // 0x78
    SubMessage_141516840* pMessage80;   // 0x80
    SubMessage_141516840* pMessage88;   // 0x88
    SubMessage_141516840* pMessage90;   // 0x90
    SubMessage_141516840* pMessage98;   // 0x98

    ~Message_141516840();
};

// 0x0000000141516840
Message_141516840::~Message_141516840()
{
    pVtbl = g_0000000141820868;
    if (pString60 != g_0000000141DEAF58)
        delete pString60;
    if (pString78 != g_0000000141DEAF58)
        delete pString78;
    if (reinterpret_cast<void*>(this) != Context_default_instance_)
    {
        delete pMessage38;
        delete pMessage50;
        delete pMessage58;
        delete pMessage80;
        delete pMessage88;
        delete pMessage90;
        delete pMessage98;
    }
    if (nUnknownCapacity >= 0)
    {
        void* pMemory = pUnknownData;
        sub_0000000140BB4BD0()->Free(pMemory);
    }
    pVtbl = g_000000014176C5F0;
}
