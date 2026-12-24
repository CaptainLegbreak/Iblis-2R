#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);
struct Array_141070150;
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

struct Lock_14109BA90
{
    char tSection[40];

    __forceinline ~Lock_14109BA90() { DeleteCriticalSection(tSection); }
};
struct Metadata_14109BA90
{
    void* p;

    __forceinline ~Metadata_14109BA90() { sub_0000000140A02FE0(this); }
};
struct MessageLite_14109BA90
{
    virtual ~MessageLite_14109BA90() {}
};
struct Message_14109BA90 : MessageLite_14109BA90
{
    Metadata_14109BA90 tMetadata;           // 0x08
    char unk0x10[0x10];

    ~Message_14109BA90() override {}
};
struct MemberA_14109BA90
{
    char data[0x18];

    __forceinline ~MemberA_14109BA90() { sub_0000000141070150((Array_141070150*)this); }
};
struct MemberD_14109BA90
{
    char data[0x20];

    __forceinline ~MemberD_14109BA90() { sub_000000014088F1C0((Map_14088F1C0*)this); }
};
struct Table_14109DCA0;
struct Deleter_14109DCA0
{
    void operator()(Table_14109DCA0* pTable) const;   // 0x000000014109DCA0
};
struct Owned_14109BA90 : Deleter_14109DCA0
{
    Table_14109DCA0* p;

    __forceinline ~Owned_14109BA90()
    {
        if (p)
            Deleter_14109DCA0()(p);
    }
};
struct Base_14109BA90
{
    virtual ~Base_14109BA90() { sub_000000014106FEC0((Array_14106FEC0*)&t010); }
    char unk0x008[8];
    MemberA_14109BA90 t010;                 // 0x10
};
struct Object_14109BA90 : Base_14109BA90
{
    Message_14109BA90 t028;                 // 0x028
    char unk0x048[0x10];
    MemberD_14109BA90 t058;                 // 0x058
    Lock_14109BA90 t078;                    // 0x078
    char unk0x0a0[8];
    MemberD_14109BA90 t0A8;                 // 0x0A8
    Lock_14109BA90 t0C8;                    // 0x0C8
    char unk0x0f0[8];
    MemberD_14109BA90 t0F8;                 // 0x0F8
    Lock_14109BA90 t118;                    // 0x118
    char unk0x140[8];
    MemberD_14109BA90 t148;                 // 0x148
    Lock_14109BA90 t168;                    // 0x168
    char unk0x190[8];
    MemberD_14109BA90 t198;                 // 0x198
    Lock_14109BA90 t1B8;                    // 0x1B8
    char unk0x1e0[8];
    MemberD_14109BA90 t1E8;                 // 0x1E8
    Lock_14109BA90 t208;                    // 0x208
    Owned_14109BA90 t230;                   // 0x230
    MemberA_14109BA90 t238;                 // 0x238

    Object_14109BA90();
    ~Object_14109BA90() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_14109BA90::Object_14109BA90() {}

// 0x000000014109BA90 thunk vdtor:Object_14109BA90
