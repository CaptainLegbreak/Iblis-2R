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
static ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
void SetEmpty_14114CB50(ProtoString_14132B2C0* p) { g_0000000141CFBD30 = p; }
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Metadata_14114CB50
{
    void* p;

    __forceinline ~Metadata_14114CB50() { sub_0000000140A02FE0(this); }
};

struct Base_14114CB50
{
    virtual ~Base_14114CB50() {}
};
struct Object_14114CB50 : Base_14114CB50
{
    Metadata_14114CB50 tMetadata;           // 0x08
    char unk0x010[8];
    ProtoString_14132B2C0* pString;         // 0x18
    ProtoString_14132B2C0* pChoice;         // 0x20: the oneof's value
    unsigned int nCase;                     // 0x28: which field of the oneof is set

    Object_14114CB50();
    ~Object_14114CB50() override { SharedDtor(); }
    __forceinline void ClearChoice(int nSet)
    {
        switch (nSet)
        {
        case 11:
            delete pChoice;
            break;
        case 12:
            delete pChoice;
            break;
        case 13:
            delete pChoice;
            break;
        }
        nCase = 0;
    }
    __forceinline void SharedDtor()
    {
        if (pString != g_0000000141CFBD30)
            delete pString;
        int nSet = *(int volatile*)&nCase;
        if (nSet != 0)
            ClearChoice(nSet);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14114CB50::Object_14114CB50() {}

// 0x000000014114CB50 thunk vdtor:Object_14114CB50
