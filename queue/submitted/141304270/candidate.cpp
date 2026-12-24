#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141304270
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141304270()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct D2BucketTable;
void Member_14006EFD0(D2BucketTable* pTable);   // 0x0000000140077120
struct Owner_0000000141298C60;
void sub_0000000141298C60(Owner_0000000141298C60* pThis);   // 0x0000000141298C60
struct Map_140084B00;
void sub_0000000140084B00(Map_140084B00* pMap);   // 0x0000000140084B00

struct MemberA_141304270
{
    char data[0x28];

    __forceinline ~MemberA_141304270() { Member_14006EFD0((D2BucketTable*)this); }
};
struct MemberB_141304270
{
    char data[0x10];

    __forceinline ~MemberB_141304270() { sub_0000000141298C60((Owner_0000000141298C60*)((void*)this)); }
};
struct MemberC_141304270
{
    char data[0x30];

    __forceinline ~MemberC_141304270() { sub_0000000140084B00((Map_140084B00*)this); }
};
struct MemberV_141304270
{
    virtual ~MemberV_141304270() {}
    void* p;
};
struct MemberW_141304270
{
    virtual ~MemberW_141304270() {}
};

struct Object_141304270
{
    MemberW_141304270 t000;                 // 0x00
    char unk0x008[0x18];
    String_141304270 t020;                  // 0x20
    String_141304270 t048;                  // 0x48
    MemberV_141304270 t070;                 // 0x70
    MemberA_141304270 t080;                 // 0x80
    char unk0xA8[0x8];
    String_141304270 t0A8;                  // 0xB0
    MemberA_141304270 t0D0;                 // 0xD8
    MemberC_141304270 t0F8;                 // 0x100
    MemberB_141304270 t128;                 // 0x130
    MemberA_141304270 t138;                 // 0x140

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_141304270(Object_141304270* pObject)
{
    delete pObject;
}

// 0x0000000141304270 thunk vdtor:Object_141304270
