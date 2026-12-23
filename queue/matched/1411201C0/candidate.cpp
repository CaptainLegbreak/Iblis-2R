#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Array_1410F4430;
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

struct Lock_1411201C0
{
    char tSection[40];

    __forceinline ~Lock_1411201C0() { DeleteCriticalSection(tSection); }
};
struct Metadata_1411201C0
{
    void* p;

    __forceinline ~Metadata_1411201C0() { sub_0000000140A7CCF0(this); }
};
struct MessageLite_1411201C0
{
    virtual ~MessageLite_1411201C0() {}
};
struct Message_1411201C0 : MessageLite_1411201C0
{
    Metadata_1411201C0 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_1411201C0() override {}
};
struct MemberA_1411201C0
{
    char data[0x18];

    __forceinline ~MemberA_1411201C0() { sub_00000001410F4430((Array_1410F4430*)this); }
};
struct MemberD_1411201C0
{
    char data[0x20];

    __forceinline ~MemberD_1411201C0() { sub_0000000140900760((Map_140900760*)this); }
};
struct Table_1411223D0;
struct Deleter_1411223D0
{
    void operator()(Table_1411223D0* pTable) const;   // 0x00000001411223D0
};
struct Owned_1411201C0 : Deleter_1411223D0
{
    Table_1411223D0* p;

    __forceinline ~Owned_1411201C0()
    {
        if (p)
            Deleter_1411223D0()(p);
    }
};
struct Base_1411201C0
{
    virtual ~Base_1411201C0() { sub_00000001410F41A0((Array_1410F41A0*)&t010); }
    char unk0x008[8];
    MemberA_1411201C0 t010;                 // 0x10
};
struct Object_1411201C0 : Base_1411201C0
{
    Message_1411201C0 t028;                 // 0x028
    char unk0x048[0x10];
    MemberD_1411201C0 t058;                 // 0x058
    Lock_1411201C0 t078;                    // 0x078
    char unk0x0a0[8];
    MemberD_1411201C0 t0A8;                 // 0x0A8
    Lock_1411201C0 t0C8;                    // 0x0C8
    char unk0x0f0[8];
    MemberD_1411201C0 t0F8;                 // 0x0F8
    Lock_1411201C0 t118;                    // 0x118
    char unk0x140[8];
    MemberD_1411201C0 t148;                 // 0x148
    Lock_1411201C0 t168;                    // 0x168
    char unk0x190[8];
    MemberD_1411201C0 t198;                 // 0x198
    Lock_1411201C0 t1B8;                    // 0x1B8
    char unk0x1e0[8];
    MemberD_1411201C0 t1E8;                 // 0x1E8
    Lock_1411201C0 t208;                    // 0x208
    Owned_1411201C0 t230;                   // 0x230
    MemberA_1411201C0 t238;                 // 0x238

    Object_1411201C0();
    ~Object_1411201C0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1411201C0::Object_1411201C0() {}

// 0x00000001411201C0 thunk vdtor:Object_1411201C0
