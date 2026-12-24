#include "D2R/Allocator.h"

struct IAllocator_415AEB00 : IAllocator {};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// A string that owns its buffer unless the top bit of its capacity is set.
struct String_14109E920
{
    char* pData;                            // 0x00
    unsigned long long nLength;             // 0x08
    long long nCapacity;                    // 0x10
    char aInline[16];                       // 0x18

    __forceinline ~String_14109E920()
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
struct Array_14109EA60;
void sub_000000014109EA60(Array_14109EA60* pArray);   // 0x000000014109EA60
struct Array_140BDC5E0;
void sub_0000000140BDC5E0(Array_140BDC5E0* pArray);   // 0x0000000140BDC5E0
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Lock_14109E920
{
    char tSection[40];

    __forceinline ~Lock_14109E920() { DeleteCriticalSection(tSection); }
};
struct Metadata_14109E920
{
    void* p;

    __forceinline ~Metadata_14109E920() { sub_0000000140A02FE0(this); }
};
struct MessageLite_14109E920
{
    virtual ~MessageLite_14109E920() {}
};
struct Message_14109E920 : MessageLite_14109E920
{
    Metadata_14109E920 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_14109E920() override {}
};
struct MemberA_14109E920
{
    char data[0x18];

    __forceinline ~MemberA_14109E920() { sub_0000000141070150((Array_141070150*)this); }
};
struct MemberB_14109E920
{
    char data[0x18];

    __forceinline ~MemberB_14109E920() { sub_0000000140BDC5E0((Array_140BDC5E0*)this); }
};
struct MemberC_14109E920
{
    char data[0x298];

    __forceinline ~MemberC_14109E920() { sub_000000014109EA60((Array_14109EA60*)this); }
};
struct MemberD_14109E920
{
    char data[0x20];

    __forceinline ~MemberD_14109E920() { sub_000000014088F1C0((Map_14088F1C0*)((void*)this)); }
};
struct Base_14109E920
{
    virtual ~Base_14109E920() { sub_000000014106FEC0((Array_14106FEC0*)&t010); }
    char unk0x008[8];
    MemberA_14109E920 t010;                 // 0x10
};
struct Object_14109E920 : Base_14109E920
{
    Message_14109E920 t028;                 // 0x028
    String_14109E920 t048;                  // 0x048
    char unk0x070[8];
    MemberB_14109E920 t078;                 // 0x078
    MemberC_14109E920 t090;                 // 0x090
    Lock_14109E920 t328;                    // 0x328
    char unk0x350[8];
    MemberD_14109E920 t358;                 // 0x358
    Lock_14109E920 t378;                    // 0x378
    char unk0x3a0[8];
    MemberD_14109E920 t3A8;                 // 0x3A8
    Lock_14109E920 t3C8;                    // 0x3C8
    char unk0x3f0[8];
    MemberD_14109E920 t3F8;                 // 0x3F8
    Lock_14109E920 t418;                    // 0x418
    MemberA_14109E920 t440;                 // 0x440

    Object_14109E920();
    ~Object_14109E920() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14109E920::Object_14109E920() {}

// 0x000000014109E920 thunk vdtor:Object_14109E920
