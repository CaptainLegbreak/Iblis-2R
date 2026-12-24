// iblis: std:c++17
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
extern const char g_0000000141806440[];   // 0x0000000141806440
struct String_140035890;
namespace google { namespace protobuf { namespace internal {
const String_140035890& GetEmptyString();   // 0x0000000140713320
} } }

// Deletes an owned string field unless it is the shared empty string.
inline void DestroyString_1413C5D40(ProtoString_1413B9650* text)
{
    if (text != g_0000000141DEAF58 && text)
    {
        if (text->nCapacity >= 0)
        {
            auto data = text->pData;
            sub_0000000140BB4BD0()->Free(data);
        }
        GetAllocator()->Free(text);
    }
}
// A message with three string fields and an inline string member.
struct Object_1413C5CE0
{
    const void* vptr;                 // 0x00
    char* pData;                      // 0x08
    unsigned long long nSize;         // 0x10
    long long nCapacity;              // 0x18
    char aBuffer[0x10];               // 0x20
    unsigned long long n30;           // 0x30
    ProtoString_1413B9650* p38;       // 0x38
    ProtoString_1413B9650* p40;       // 0x40
    ProtoString_1413B9650* p48;       // 0x48
    int n50;                          // 0x50

    Object_1413C5CE0()
    {
        vptr = g_0000000141806440;
        nSize = 0;
        pData = aBuffer;
        nCapacity = (long long)0x800000000000000Full;
        pData[0] = 0;
        ::google::protobuf::internal::GetEmptyString();
        ProtoString_1413B9650* pDefault = g_0000000141DEAF58;
        p38 = pDefault;
        p40 = pDefault;
        p48 = pDefault;
        n30 = 0;
        n50 = 0;
    }
    ~Object_1413C5CE0();   // 0x00000001413C5D40
};

struct Service_14135D400
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Handle(int nKind, const Object_1413C5CE0& tMessage);

    void SendEmpty(int nKind);
};

// Hands the service a freshly constructed, empty message of this type.
// 0x000000014135D400
void Service_14135D400::SendEmpty(int nKind)
{
    Handle(nKind, Object_1413C5CE0());
}
