#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_141073D60
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_141073D60()
    {
        if (nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Array_141070150;
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
struct Table_141075370;
void sub_0000000141075370(Table_141075370* pThis);   // 0x0000000141075370
struct Array_141075300;
void sub_0000000141075300(Array_141075300* pArray);   // 0x0000000141075300
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Lock_141073D60
{
    char tSection[40];

    __forceinline ~Lock_141073D60() { DeleteCriticalSection(tSection); }
};
struct Metadata_141073D60
{
    void* p;

    __forceinline ~Metadata_141073D60() { sub_0000000140A02FE0(this); }
};
struct MessageLite_141073D60
{
    virtual ~MessageLite_141073D60() {}
};
struct Message_141073D60 : MessageLite_141073D60
{
    Metadata_141073D60 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_141073D60() override {}
};
struct MemberA_141073D60
{
    char data[0x18];

    __forceinline ~MemberA_141073D60() { sub_0000000141070150((Array_141070150*)this); }
};
struct MemberB_141073D60
{
    char data[0x18];

    __forceinline ~MemberB_141073D60() { sub_0000000141075300((Array_141075300*)this); }
};
struct MemberC_141073D60
{
    char data[0x20];

    __forceinline ~MemberC_141073D60() { sub_0000000141075370((Table_141075370*)this); }
};
struct MemberD_141073D60
{
    char data[0x20];

    __forceinline ~MemberD_141073D60() { sub_000000014088F1C0((Map_14088F1C0*)((void*)this)); }
};
struct Base_141073D60
{
    virtual ~Base_141073D60() { sub_000000014106FEC0((Array_14106FEC0*)&t010); }
    char unk0x008[8];
    MemberA_141073D60 t010;                 // 0x10
};
struct Object_141073D60 : Base_141073D60
{
    Message_141073D60 t028;                 // 0x28
    String_141073D60 t048;                  // 0x48
    char unk0x070[8];
    MemberB_141073D60 t078;                 // 0x78
    Lock_141073D60 t090;                    // 0x90
    char unk0x0b8[8];
    MemberC_141073D60 t0C0;                 // 0xC0
    Lock_141073D60 t0E0;                    // 0xE0
    char unk0x108[8];
    MemberC_141073D60 t110;                 // 0x110
    Lock_141073D60 t130;                    // 0x130
    char unk0x158[8];
    MemberD_141073D60 t160;                 // 0x160
    Lock_141073D60 t180;                    // 0x180
    MemberA_141073D60 t1A8;                 // 0x1A8

    Object_141073D60();
    ~Object_141073D60() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141073D60::Object_141073D60() {}

// 0x0000000141073D60 thunk vdtor:Object_141073D60
