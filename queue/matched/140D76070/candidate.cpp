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
struct SubMessage_140D76070
{
    virtual ~SubMessage_140D76070();
};

// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Object_140D75A90;
// the default instance
extern Object_140D75A90* UserReportV4_default_instance_;   // 0x0000000141DEB8E0

// A generated message with 2 string fields and 13 submessages.
struct Message_140D76070
{
    char aPad00[0x18];   // 0x00
    ProtoString_1413B9650* pString18;   // 0x18
    ProtoString_1413B9650* pString20;   // 0x20
    SubMessage_140D76070* pMessage28;   // 0x28
    SubMessage_140D76070* pMessage30;   // 0x30
    SubMessage_140D76070* pMessage38;   // 0x38
    SubMessage_140D76070* pMessage40;   // 0x40
    char aPad48[0x18];   // 0x48
    SubMessage_140D76070* pMessage60;   // 0x60
    SubMessage_140D76070* pMessage68;   // 0x68
    SubMessage_140D76070* pMessage70;   // 0x70
    SubMessage_140D76070* pMessage78;   // 0x78
    SubMessage_140D76070* pMessage80;   // 0x80
    SubMessage_140D76070* pMessage88;   // 0x88
    SubMessage_140D76070* pMessage90;   // 0x90
    SubMessage_140D76070* pMessage98;   // 0x98
    SubMessage_140D76070* pMessageA0;   // 0xA0

    void SharedDtor();
};

// protobuf's generated SharedDtor: deletes the strings that aren't the shared empty one, and, unless this is the default
// instance, the submessages.
// 0x0000000140D76070
void Message_140D76070::SharedDtor()
{
    if (pString18 != g_0000000141DEAF58)
        delete pString18;
    if (pString20 != g_0000000141DEAF58)
        delete pString20;
    if (reinterpret_cast<Object_140D75A90*>(this) != UserReportV4_default_instance_)
    {
        delete pMessage28;
        delete pMessage30;
        delete pMessage38;
        delete pMessage40;
        delete pMessage60;
        delete pMessage68;
        delete pMessage70;
        delete pMessage78;
        delete pMessage80;
        delete pMessage88;
        delete pMessage90;
        delete pMessage98;
        delete pMessageA0;
    }
}
