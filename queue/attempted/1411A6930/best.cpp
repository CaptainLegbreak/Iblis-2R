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
extern ProtoString_1413B9650* const g_0000000141DEAF58;   // 0x0000000141DEAF58
struct Object_1411A6930;
extern Object_1411A6930* g_0000000141E0F9C0;   // 0x0000000141E0F9C0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0
struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520

struct Message_1411A6930
{
    virtual ~Message_1411A6930();
};
struct Metadata_1411A6930
{
    void* p;

    __forceinline ~Metadata_1411A6930() { sub_0000000140A7CCF0(this); }
};
struct Repeated_1411A6930
{
    char data[0x18];

    __forceinline ~Repeated_1411A6930() { sub_0000000140724520((Array_140724520*)this); }
};
struct __declspec(novtable) Base_1411A6930
{
    virtual ~Base_1411A6930() {}
};
struct Object_1411A6930 : Base_1411A6930
{
    Metadata_1411A6930 tMetadata;           // 0x08
    char unk0x010[8];
    Message_1411A6930* p18;                 // 0x18
    Message_1411A6930* p20;                 // 0x20
    ProtoString_1413B9650* volatile pString;         // 0x28
    Repeated_1411A6930 t030;                // 0x30
    char unk0x048[8];
    Message_1411A6930* pChoice;             // 0x50: the oneof's value
    unsigned int nCase;                     // 0x58: which field of the oneof is set

    Object_1411A6930();
    ~Object_1411A6930() override { SharedDtor(); }
    __forceinline static void DeleteString(ProtoString_1413B9650*& p) { if (p != g_0000000141DEAF58) delete p; }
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
        if (this != g_0000000141E0F9C0)
        {
            delete p18;
            delete p20;
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1411A6930::Object_1411A6930() {}

// 0x00000001411A6930 thunk vdtor:Object_1411A6930
