#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1408AA130
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_1408AA130()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

#include <intrin.h>

// An object with a reference count; the last release destroys it.
struct Shared_1408AA130
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct SharedPtr_1408AA130
{
    Shared_1408AA130* pShared;

    __forceinline ~SharedPtr_1408AA130()
    {
        Shared_1408AA130* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

struct Owned_1408AA130;
void Release(Owned_1408AA130* pOwned);   // 0x000000014089C0D0
// iblis: differs the object to destroy is passed; the function itself only forwards it
struct Owner_1408AA130
{
    Owned_1408AA130* pOwned;

    __forceinline ~Owner_1408AA130()
    {
        if (pOwned)
            Release(pOwned);
    }
};

struct Object_1408AA130
{
    String_1408AA130 tName;                 // 0x08
    char unk0x030[0xA8];
    SharedPtr_1408AA130 tShared;            // 0xD8
    char unk0x0e0[8];
    Owner_1408AA130 tOwner;                 // 0xE8

    Object_1408AA130();
    virtual void sub_00000001408A9F40();   // 0x00000001408A9F40
    virtual ~Object_1408AA130() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1408AA130::Object_1408AA130() {}

// 0x00000001408AA130 thunk vdtor:Object_1408AA130
