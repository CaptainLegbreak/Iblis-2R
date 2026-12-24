#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141495A90
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_141495A90()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Array_1406D70E0
{
    void** ppData;
    int nCapacity, nCount;

    ~Array_1406D70E0();                     // 0x00000001406D70E0
};

struct Base_141495A90
{
    virtual ~Base_141495A90() {}
};
struct Object_141495A90 : Base_141495A90
{
    String_141495A90 tName;                 // 0x008
    char unk0x030[0x38];
    Array_1406D70E0 t068;                   // 0x068
    char unk0x078[8];
    Array_1406D70E0 t080;                   // 0x080
    char unk0x090[0x18];
    Array_1406D70E0 t0A8;                   // 0x0A8
    char unk0x0b8[8];
    Array_1406D70E0 t0C0;                   // 0x0C0
    char unk0x0d0[8];
    Array_1406D70E0 t0D8;                   // 0x0D8
    char unk0x0e8[0x18];
    Array_1406D70E0 t100;                   // 0x100

    Object_141495A90();
    ~Object_141495A90() override { sub_0000000141495B70(); }
    void sub_0000000141495B70();            // 0x0000000141495B70
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141495A90::Object_141495A90() {}

// 0x0000000141495A90 thunk vdtor:Object_141495A90
