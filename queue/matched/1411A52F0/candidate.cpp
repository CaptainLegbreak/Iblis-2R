#include "D2R/Allocator.h"
#include <intrin.h>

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
void SetEmpty_1411A52F0(ProtoString_1413B9650* p) { g_0000000141DEAF58 = p; }
struct Object_1411A52F0;
struct Object_1411A67E0;
extern Object_1411A67E0* default_instance_;   // 0x0000000141E0F9E0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Message_1411A52F0
{
    virtual ~Message_1411A52F0();
};
struct Metadata_1411A52F0
{
    void* p;

    __forceinline ~Metadata_1411A52F0() { sub_0000000140A7CCF0(this); }
};
struct Repeated_1411A52F0
{
    char data[0x18];

    __forceinline ~Repeated_1411A52F0() { sub_0000000140724520((Array_140724520*)this); }
};
struct Base_1411A52F0
{
    virtual ~Base_1411A52F0() {}
};
struct Object_1411A52F0 : Base_1411A52F0
{
    Metadata_1411A52F0 tMetadata;           // 0x08
    char unk0x010[8];
    Message_1411A52F0* p18;                 // 0x18
    Message_1411A52F0* p20;                 // 0x20
    ProtoString_1413B9650* pString;         // 0x28
    Repeated_1411A52F0 t030;                // 0x30
    Repeated_1411A52F0 t048;                // 0x48
    Repeated_1411A52F0 t060;                // 0x60
    Message_1411A52F0* p78;                 // 0x78
    char unk0x080[8];
    Message_1411A52F0* pChoice;             // 0x88: the oneof's value
    unsigned int nCase;                     // 0x90: which field of the oneof is set

    Object_1411A52F0();
    ~Object_1411A52F0() override { SharedDtor(); }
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
        if (pString != g_0000000141DEAF58)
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
Object_1411A52F0::Object_1411A52F0() {}

// 0x00000001411A52F0 thunk vdtor:Object_1411A52F0
