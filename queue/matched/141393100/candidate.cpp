#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141393100
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141393100()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct D2BucketTable;
void Member_140079D20(D2BucketTable* pTable);   // 0x0000000140085E30
struct Owner_000000014131F210;
void sub_000000014131F210(Owner_000000014131F210* pThis);   // 0x000000014131F210
struct Map_140095510;
void sub_0000000140095510(Map_140095510* pMap);   // 0x0000000140095510

struct MemberA_141393100
{
    char data[0x28];

    __forceinline ~MemberA_141393100() { Member_140079D20((D2BucketTable*)this); }
};
struct MemberB_141393100
{
    char data[0x10];

    __forceinline ~MemberB_141393100() { sub_000000014131F210((Owner_000000014131F210*)((void*)this)); }
};
struct MemberC_141393100
{
    char data[0x30];

    __forceinline ~MemberC_141393100() { sub_0000000140095510((Map_140095510*)this); }
};
struct MemberV_141393100
{
    virtual ~MemberV_141393100() {}
    void* p;
};
struct MemberW_141393100
{
    virtual ~MemberW_141393100() {}
};

struct Object_141393100
{
    MemberW_141393100 t000;                 // 0x00
    char unk0x008[0x18];
    String_141393100 t020;                  // 0x20
    String_141393100 t048;                  // 0x48
    MemberV_141393100 t070;                 // 0x70
    MemberA_141393100 t080;                 // 0x80
    String_141393100 t0A8;                  // 0xA8
    MemberA_141393100 t0D0;                 // 0xD0
    MemberC_141393100 t0F8;                 // 0xF8
    MemberB_141393100 t128;                 // 0x128
    MemberA_141393100 t138;                 // 0x138

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141393100(Object_141393100* pObject)
{
    delete pObject;
}

// 0x0000000141393100 thunk vdtor:Object_141393100
