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
void SetEmpty_140733250(ProtoString_1413B9650* p) { g_0000000141DEAF58 = p; }
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_140733250
{
    void* p;

    __forceinline ~Metadata_140733250() { sub_0000000140A7CCF0(this); }
};

// The unsized delete: takes the current allocator first, then checks for null.
__forceinline void Free_140733250(void* pMemory)
{
    IAllocator* pAllocator = GetAllocator();
    if (pMemory)
        pAllocator->Free(pMemory);
}
struct RepeatedField_140733250
{
    void* pElements;                        // 0x00
    char unk0x08[8];

    __forceinline ~RepeatedField_140733250() { Free_140733250(pElements); }
};
struct Base_140733250
{
    virtual ~Base_140733250() {}
};
struct Object_140733250 : Base_140733250
{
    Metadata_140733250 tMetadata;           // 0x08
    char unk0x010[0x10];
    RepeatedField_140733250 t020;           // 0x20
    char unk0x030[8];
    ProtoString_1413B9650* pString;         // 0x38
    char unk0x040[8];
    RepeatedField_140733250 t048;           // 0x48
    RepeatedField_140733250 t058;           // 0x58

    Object_140733250();
    ~Object_140733250() override { 
        if (pString != g_0000000141DEAF58)
            delete pString;
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140733250::Object_140733250() {}

// 0x0000000140733250 thunk vdtor:Object_140733250
