#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1415240D0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_1415240D0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Array_140746DE0
{
    void** ppData;
    int nCapacity, nCount;

    ~Array_140746DE0();                     // 0x0000000140746DE0
};

struct Base_1415240D0
{
    virtual ~Base_1415240D0() {}
};
struct Object_1415240D0 : Base_1415240D0
{
    String_1415240D0 tName;                 // 0x008
    char unk0x030[0x38];
    Array_140746DE0 t068;                   // 0x068
    char unk0x078[8];
    Array_140746DE0 t080;                   // 0x080
    char unk0x090[0x18];
    Array_140746DE0 t0A8;                   // 0x0A8
    char unk0x0b8[8];
    Array_140746DE0 t0C0;                   // 0x0C0
    char unk0x0d0[8];
    Array_140746DE0 t0D8;                   // 0x0D8
    char unk0x0e8[0x18];
    Array_140746DE0 t100;                   // 0x100

    Object_1415240D0();
    ~Object_1415240D0() override { sub_00000001415241B0(); }
    void sub_00000001415241B0();            // 0x00000001415241B0
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1415240D0::Object_1415240D0() {}

// 0x00000001415240D0 thunk vdtor:Object_1415240D0
