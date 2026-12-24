#include "D2R/Allocator.h"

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
void SetEmpty_141216790(ProtoString_14132B2C0* p) { g_0000000141CFBD30 = p; }
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_141216790
{
    void* p;

    __forceinline ~Metadata_141216790() { sub_0000000140A02FE0(this); }
};

static ProtoString_14132B2C0* g_0000000141D211E8;   // 0x0000000141D211E8
void SetDefault_141216790(ProtoString_14132B2C0* p) { g_0000000141D211E8 = p; }
void sub_0000000140A2F860(void* pMember);   // 0x0000000140A2F860

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820

struct Repeated_141216790
{
    char data[0x18];

    __forceinline ~Repeated_141216790() { sub_00000001406B4820((Array_1406B4820*)this); }
};
struct Extensions_141216790
{
    char data[0x28];

    __forceinline ~Extensions_141216790() { sub_0000000140A2F860((void*)this); }
};
struct Base_141216790
{
    virtual ~Base_141216790() {}
};
struct Object_141216790 : Base_141216790
{
    Extensions_141216790 tExtensions;       // 0x08
    Metadata_141216790 tMetadata;           // 0x30
    char unk0x038[0x10];
    Repeated_141216790 t048;                // 0x48
    Repeated_141216790 t060;                // 0x60
    char unk0x078[8];
    ProtoString_14132B2C0* p080;            // 0x80
    ProtoString_14132B2C0* p088;            // 0x88

    Object_141216790();
    ~Object_141216790() override { 
        if (p080 != g_0000000141CFBD30)
            delete p080;
        if (p088 != g_0000000141D211E8)
            delete p088;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141216790::Object_141216790() {}

// 0x0000000141216790 thunk vdtor:Object_141216790
