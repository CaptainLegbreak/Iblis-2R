#include "D2R/Allocator.h"
#include <intrin.h>

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// protobuf's string: 0x28 bytes with a buffer of its own.
struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline ~ProtoString_14132B2C0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches
// this global; the helper only keeps it from being taken for a constant.
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
void SetEmpty_141120C30(ProtoString_14132B2C0* p) { g_0000000141CFBD30 = p; }
struct Object_141120C30;
struct Object_141122120;
extern Object_141122120* default_instance_;   // 0x0000000141D20770
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0
struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Message_141120C30
{
    virtual ~Message_141120C30();
};
struct Metadata_141120C30
{
    void* p;

    __forceinline ~Metadata_141120C30() { sub_0000000140A02FE0(this); }
};
struct Repeated_141120C30
{
    char data[0x18];

    __forceinline ~Repeated_141120C30() { sub_00000001406B4820((Array_1406B4820*)this); }
};
struct Base_141120C30
{
    virtual ~Base_141120C30() {}
};
struct Object_141120C30 : Base_141120C30
{
    Metadata_141120C30 tMetadata;           // 0x08
    char unk0x010[8];
    Message_141120C30* p18;                 // 0x18
    Message_141120C30* p20;                 // 0x20
    ProtoString_14132B2C0* pString;         // 0x28
    Repeated_141120C30 t030;                // 0x30
    Repeated_141120C30 t048;                // 0x48
    Repeated_141120C30 t060;                // 0x60
    Message_141120C30* p78;                 // 0x78
    char unk0x080[8];
    Message_141120C30* pChoice;             // 0x88: the oneof's value
    unsigned int nCase;                     // 0x90: which field of the oneof is set

    Object_141120C30();
    ~Object_141120C30() override { SharedDtor(); }
    __forceinline void ClearChoice()
    {
        switch (nCase)
        {
        case 110:
            delete pChoice;
            break;
        }
        nCase = 0;
    }
    __forceinline void SharedDtor()
    {
        if (pString != g_0000000141CFBD30)
            delete pString;
        if (nCase)
            ClearChoice();
        if ((void*)this != default_instance_)
        {
            delete p18;
            delete p20;
            delete p78;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141120C30::Object_141120C30() {}

// 0x0000000141120C30 thunk vdtor:Object_141120C30
