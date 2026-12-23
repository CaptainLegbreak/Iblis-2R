#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_1410F8100
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_1410F8100()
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
struct Table_1410F9710;
void sub_00000001410F9710(Table_1410F9710* pThis);   // 0x00000001410F9710
struct Array_1410F96A0;
void sub_00000001410F96A0(Array_1410F96A0* pArray);   // 0x00000001410F96A0
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Lock_1410F8100
{
    char tSection[40];

    __forceinline ~Lock_1410F8100() { DeleteCriticalSection(tSection); }
};
struct Metadata_1410F8100
{
    void* p;

    __forceinline ~Metadata_1410F8100() { sub_0000000140A7CCF0(this); }
};
struct MessageLite_1410F8100
{
    virtual ~MessageLite_1410F8100() {}
};
struct Message_1410F8100 : MessageLite_1410F8100
{
    Metadata_1410F8100 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_1410F8100() override {}
};
struct MemberA_1410F8100
{
    char data[0x18];

    __forceinline ~MemberA_1410F8100() { sub_00000001410F4430((Array_1410F4430*)this); }
};
struct MemberB_1410F8100
{
    char data[0x18];

    __forceinline ~MemberB_1410F8100() { sub_00000001410F96A0((Array_1410F96A0*)this); }
};
struct MemberC_1410F8100
{
    char data[0x20];

    __forceinline ~MemberC_1410F8100() { sub_00000001410F9710((Table_1410F9710*)this); }
};
struct MemberD_1410F8100
{
    char data[0x20];

    __forceinline ~MemberD_1410F8100() { sub_0000000140900760((Map_140900760*)((void*)this)); }
};
struct Base_1410F8100
{
    virtual ~Base_1410F8100() { sub_00000001410F41A0((Array_1410F41A0*)&t010); }
    char unk0x008[8];
    MemberA_1410F8100 t010;                 // 0x10
};
struct Object_1410F8100 : Base_1410F8100
{
    Message_1410F8100 t028;                 // 0x28
    String_1410F8100 t048;                  // 0x48
    char unk0x070[8];
    MemberB_1410F8100 t078;                 // 0x78
    Lock_1410F8100 t090;                    // 0x90
    char unk0x0b8[8];
    MemberC_1410F8100 t0C0;                 // 0xC0
    Lock_1410F8100 t0E0;                    // 0xE0
    char unk0x108[8];
    MemberC_1410F8100 t110;                 // 0x110
    Lock_1410F8100 t130;                    // 0x130
    char unk0x158[8];
    MemberD_1410F8100 t160;                 // 0x160
    Lock_1410F8100 t180;                    // 0x180
    MemberA_1410F8100 t1A8;                 // 0x1A8

    Object_1410F8100();
    ~Object_1410F8100() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410F8100::Object_1410F8100() {}

// 0x00000001410F8100 thunk vdtor:Object_1410F8100
