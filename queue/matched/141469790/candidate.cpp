#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141469790
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141469790()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Object_141469790
{
    char unk0x000[8];
    String_141469790 t008;                 // 0x008
    String_141469790 t030;                 // 0x030
    String_141469790 t058;                 // 0x058
    String_141469790 t080;                 // 0x080
    String_141469790 t0A8;                 // 0x0A8
    String_141469790 t0D0;                 // 0x0D0
    String_141469790 t0F8;                 // 0x0F8
    String_141469790 t120;                 // 0x120

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141469790(Object_141469790* pObject)
{
    delete pObject;
}

// 0x0000000141469790 thunk vdtor:Object_141469790
