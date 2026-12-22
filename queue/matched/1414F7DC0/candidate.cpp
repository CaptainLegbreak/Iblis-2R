#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1414F7DC0
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1414F7DC0()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Object_1414F7DC0
{
    char unk0x000[8];
    String_1414F7DC0 t008;                 // 0x008
    String_1414F7DC0 t030;                 // 0x030
    String_1414F7DC0 t058;                 // 0x058
    String_1414F7DC0 t080;                 // 0x080
    String_1414F7DC0 t0A8;                 // 0x0A8
    String_1414F7DC0 t0D0;                 // 0x0D0
    String_1414F7DC0 t0F8;                 // 0x0F8
    String_1414F7DC0 t120;                 // 0x120

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_1414F7DC0(Object_1414F7DC0* pObject)
{
    delete pObject;
}

// 0x00000001414F7DC0 thunk vdtor:Object_1414F7DC0
