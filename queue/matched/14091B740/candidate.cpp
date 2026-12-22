#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_14091B740
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[0x10];

    __forceinline ~String_14091B740()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

#include <intrin.h>

// An object with a reference count; the last release destroys it.
struct Shared_14091B740
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct SharedPtr_14091B740
{
    Shared_14091B740* pShared;

    __forceinline ~SharedPtr_14091B740()
    {
        Shared_14091B740* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

struct Owned_14091B740;
void sub_000000014090D6F0(Owned_14091B740* pOwned);   // 0x000000014090D6F0
// iblis: differs the object to destroy is passed; the function itself only forwards it
struct Owner_14091B740
{
    Owned_14091B740* pOwned;

    __forceinline ~Owner_14091B740()
    {
        if (pOwned)
            sub_000000014090D6F0(pOwned);
    }
};

struct Object_14091B740
{
    String_14091B740 tName;                 // 0x08
    char unk0x030[0xA8];
    SharedPtr_14091B740 tShared;            // 0xD8
    char unk0x0e0[8];
    Owner_14091B740 tOwner;                 // 0xE8

    Object_14091B740();
    virtual void sub_000000014091B550();   // 0x000000014091B550
    virtual ~Object_14091B740() {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14091B740::Object_14091B740() {}

// 0x000000014091B740 thunk vdtor:Object_14091B740
