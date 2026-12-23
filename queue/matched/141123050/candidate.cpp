#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141123050
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141123050()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Array_1410F4430;
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
struct Array_141123190;
void sub_0000000141123190(Array_141123190* pArray);   // 0x0000000141123190
struct Array_140C579E0;
void sub_0000000140C579E0(Array_140C579E0* pArray);   // 0x0000000140C579E0
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Lock_141123050
{
    char tSection[40];

    __forceinline ~Lock_141123050() { DeleteCriticalSection(tSection); }
};
struct Metadata_141123050
{
    void* p;

    __forceinline ~Metadata_141123050() { sub_0000000140A7CCF0(this); }
};
struct MessageLite_141123050
{
    virtual ~MessageLite_141123050() {}
};
struct Message_141123050 : MessageLite_141123050
{
    Metadata_141123050 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_141123050() override {}
};
struct MemberA_141123050
{
    char data[0x18];

    __forceinline ~MemberA_141123050() { sub_00000001410F4430((Array_1410F4430*)this); }
};
struct MemberB_141123050
{
    char data[0x18];

    __forceinline ~MemberB_141123050() { sub_0000000140C579E0((Array_140C579E0*)this); }
};
struct MemberC_141123050
{
    char data[0x298];

    __forceinline ~MemberC_141123050() { sub_0000000141123190((Array_141123190*)this); }
};
struct MemberD_141123050
{
    char data[0x20];

    __forceinline ~MemberD_141123050() { sub_0000000140900760((Map_140900760*)((void*)this)); }
};
struct Base_141123050
{
    virtual ~Base_141123050() { sub_00000001410F41A0((Array_1410F41A0*)&t010); }
    char unk0x008[8];
    MemberA_141123050 t010;                 // 0x10
};
struct Object_141123050 : Base_141123050
{
    Message_141123050 t028;                 // 0x028
    String_141123050 t048;                  // 0x048
    char unk0x070[8];
    MemberB_141123050 t078;                 // 0x078
    MemberC_141123050 t090;                 // 0x090
    Lock_141123050 t328;                    // 0x328
    char unk0x350[8];
    MemberD_141123050 t358;                 // 0x358
    Lock_141123050 t378;                    // 0x378
    char unk0x3a0[8];
    MemberD_141123050 t3A8;                 // 0x3A8
    Lock_141123050 t3C8;                    // 0x3C8
    char unk0x3f0[8];
    MemberD_141123050 t3F8;                 // 0x3F8
    Lock_141123050 t418;                    // 0x418
    MemberA_141123050 t440;                 // 0x440

    Object_141123050();
    ~Object_141123050() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141123050::Object_141123050() {}

// 0x0000000141123050 thunk vdtor:Object_141123050
