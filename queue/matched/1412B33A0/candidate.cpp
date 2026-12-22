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
void SetEmpty_1412B33A0(ProtoString_1413B9650* p) { g_0000000141DEAF58 = p; }
struct Array_140746DE0
{
    char aData[0x18];
    ~Array_140746DE0();   // 0x0000000140746DE0
};
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_1412B33A0
{
    void* p;

    __forceinline ~Metadata_1412B33A0() { sub_0000000140A7CCF0(this); }
};

// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_1412B33A0(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct RepeatedField_1412B33A0
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_1412B33A0() { Free_1412B33A0(pElements); }
};
struct Base_1412B33A0
{
    virtual ~Base_1412B33A0() {}
};
struct Object_1412B33A0 : Base_1412B33A0
{
    Metadata_1412B33A0 tMetadata;           // 0x08
    char unk0x010[8];
    ProtoString_1413B9650* pString;         // 0x18
    Array_140746DE0 t020;                   // 0x20
    RepeatedField_1412B33A0 t038;           // 0x38
    char unk0x048[0x10];
    RepeatedField_1412B33A0 t058;           // 0x58
    char unk0x068[8];
    RepeatedField_1412B33A0 t070;           // 0x70

    Object_1412B33A0();
    ~Object_1412B33A0() override { 
        if (pString != g_0000000141DEAF58)
            delete pString;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1412B33A0::Object_1412B33A0() {}

// 0x00000001412B33A0 thunk vdtor:Object_1412B33A0
