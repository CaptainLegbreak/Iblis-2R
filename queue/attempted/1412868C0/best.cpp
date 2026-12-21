// Destructor of a generated message with two string fields and one sub-message: deletes each string that is not the
// shared empty one and, unless this is the default instance, the sub-message; then the base message's destructor.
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
extern const char g_00000001417ED550[];   // 0x00000001417ED550
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct SubMessage_1412868C0
{
    virtual ~SubMessage_1412868C0();
};

// The base message: its destructor leaves the base vtable.
struct Base_1407146B0
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_1407146B0()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

// the default instance
struct Deletable_0000000141286370;
extern Deletable_0000000141286370* g_0000000141E10350;   // 0x0000000141E10350

struct Message_1412868C0 : Base_1407146B0
{
    ProtoString_1413B9650* pString18;       // 0x18
    char aPad20[0x08];
    ProtoString_1413B9650* pString28;       // 0x28
    SubMessage_1412868C0* pSub30;           // 0x30

    ~Message_1412868C0();
};

// 0x00000001412868C0
Message_1412868C0::~Message_1412868C0()
{
    pVtbl = g_00000001417ED550;
    if (pString18 != g_0000000141DEAF58)
        delete pString18;
    if (pString28 != g_0000000141DEAF58)
        delete pString28;
    if ((void*)this != (void*)g_0000000141E10350)
        delete pSub30;
}
