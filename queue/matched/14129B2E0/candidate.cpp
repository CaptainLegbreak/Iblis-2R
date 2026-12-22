#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// protobuf's string: 0x28 bytes with a buffer of its own.
struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];                     // 0x18

    __forceinline ~ProtoString_1413B9650()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// non-original: internal linkage tells the compiler what link-time code generation knew, that no pointer reaches
// this global; the helper only keeps it from being taken for a constant.
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void SetEmpty_14129B2E0(ProtoString_1413B9650* p) { g_0000000141DEAF58 = p; }
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_14129B2E0
{
    void* p;

    __forceinline ~Metadata_14129B2E0() { sub_0000000140A7CCF0(this); }
};

static ProtoString_1413B9650* g_0000000141E10408;   // 0x0000000141E10408
void SetDefault_14129B2E0(ProtoString_1413B9650* p) { g_0000000141E10408 = p; }
void sub_0000000140AA96B0(void* pMember);   // 0x0000000140AA96B0

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Repeated_14129B2E0
{
    char data[0x18];

    __forceinline ~Repeated_14129B2E0() { sub_0000000140724520((Array_140724520*)this); }
};
struct Extensions_14129B2E0
{
    char data[0x28];

    __forceinline ~Extensions_14129B2E0() { sub_0000000140AA96B0((void*)this); }
};
struct Base_14129B2E0
{
    virtual ~Base_14129B2E0() {}
};
struct Object_14129B2E0 : Base_14129B2E0
{
    Extensions_14129B2E0 tExtensions;       // 0x08
    Metadata_14129B2E0 tMetadata;           // 0x30
    char unk0x038[0x10];
    Repeated_14129B2E0 t048;                // 0x48
    Repeated_14129B2E0 t060;                // 0x60
    char unk0x078[8];
    ProtoString_1413B9650* p080;            // 0x80
    ProtoString_1413B9650* p088;            // 0x88

    Object_14129B2E0();
    ~Object_14129B2E0() override { 
        if (p080 != g_0000000141DEAF58)
            delete p080;
        if (p088 != g_0000000141E10408)
            delete p088;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14129B2E0::Object_14129B2E0() {}

// 0x000000014129B2E0 thunk vdtor:Object_14129B2E0
