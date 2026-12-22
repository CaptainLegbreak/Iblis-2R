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
static ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58
void SetEmpty_1411D1320(ProtoString_1413B9650* p) { g_0000000141DEAF58 = p; }
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Metadata_1411D1320
{
    void* p;

    __forceinline ~Metadata_1411D1320() { sub_0000000140A7CCF0(this); }
};

struct Base_1411D1320
{
    virtual ~Base_1411D1320() {}
};
struct Object_1411D1320 : Base_1411D1320
{
    Metadata_1411D1320 tMetadata;           // 0x08
    char unk0x010[8];
    ProtoString_1413B9650* pString;         // 0x18
    ProtoString_1413B9650* pChoice;         // 0x20: the oneof's value
    unsigned int nCase;                     // 0x28: which field of the oneof is set

    Object_1411D1320();
    ~Object_1411D1320() override { SharedDtor(); }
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
        if (pString != g_0000000141DEAF58)
            delete pString;
        int nSet = *(int volatile*)&nCase;
        if (nSet != 0)
            ClearChoice(nSet);
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1411D1320::Object_1411D1320() {}

// 0x00000001411D1320 thunk vdtor:Object_1411D1320
