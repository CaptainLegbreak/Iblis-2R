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
void SetEmpty_14122E850(ProtoString_14132B2C0* p) { g_0000000141CFBD30 = p; }
struct Array_1406D70E0
{
    char aData[0x18];
    ~Array_1406D70E0();   // 0x00000001406D70E0
};
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_14122E850
{
    void* p;

    __forceinline ~Metadata_14122E850() { sub_0000000140A02FE0(this); }
};

// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_14122E850(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct RepeatedField_14122E850
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_14122E850() { Free_14122E850(pElements); }
};
struct Base_14122E850
{
    virtual ~Base_14122E850() {}
};
struct Object_14122E850 : Base_14122E850
{
    Metadata_14122E850 tMetadata;           // 0x08
    char unk0x010[8];
    ProtoString_14132B2C0* pString;         // 0x18
    Array_1406D70E0 t020;                   // 0x20
    RepeatedField_14122E850 t038;           // 0x38
    char unk0x048[0x10];
    RepeatedField_14122E850 t058;           // 0x58
    char unk0x068[8];
    RepeatedField_14122E850 t070;           // 0x70

    Object_14122E850();
    ~Object_14122E850() override { 
        if (pString != g_0000000141CFBD30)
            delete pString;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14122E850::Object_14122E850() {}

// 0x000000014122E850 thunk vdtor:Object_14122E850
