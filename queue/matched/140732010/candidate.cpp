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
extern const char g_000000014174CF38[];   // 0x000000014174CF38
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct sub_0000000140731C40_Object;
extern sub_0000000140731C40_Object* ItemChronicleAdded_default_instance_;   // 0x0000000141DDCDC8

// The base message: its destructor leaves the base vtable.
struct Base_140732010
{
    const void* pVtbl;   // 0x00
    char aMetadata[0x10];   // 0x08

    ~Base_140732010()
    {
        sub_0000000140A7CCF0(aMetadata);
        pVtbl = g_000000014176C5F0;
    }
};

struct SubMessage_140732010
{
    virtual ~SubMessage_140732010();
};

// A generated message with a string and two sub-messages.
struct Message_140732010 : Base_140732010
{
    SubMessage_140732010* pFirst;       // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    SubMessage_140732010* pSecond;      // 0x28

    ~Message_140732010()
    {
        // non-original: the class's vtable store, written once per branch so it stays after the first string check
        if (pString20 != g_0000000141DEAF58)
        {
            pVtbl = g_000000014174CF38;
            if (pString20)
                delete pString20;
        }
        else
            pVtbl = g_000000014174CF38;
        if (reinterpret_cast<sub_0000000140731C40_Object*>(this) != ItemChronicleAdded_default_instance_)
        {
            delete pFirst;
            delete pSecond;
        }
    }
};

// The message's destructor: frees the string unless shared, and the sub-messages unless this is the default instance.
// 0x0000000140732010
void sub_0000000140732010(Message_140732010* pMessage)
{
    pMessage->~Message_140732010();
}
