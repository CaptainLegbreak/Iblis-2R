#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);

struct Array_141070150;
void sub_0000000141070150(Array_141070150* pArray);   // 0x0000000141070150
struct Array_14106FEC0;
void sub_000000014106FEC0(Array_14106FEC0* pArray);   // 0x000000014106FEC0
struct Map_14088F1C0;
void sub_000000014088F1C0(Map_14088F1C0* pMap);   // 0x000000014088F1C0
void sub_00000001410686F0(char** ppObject);   // 0x00000001410686F0

struct Lock_141066DF0
{
    char tSection[40];

    __forceinline ~Lock_141066DF0() { DeleteCriticalSection(tSection); }
};
struct Held_14005FCE0
{
    virtual void Destroy(int nFlags);
};
struct Tagged14005F1C0
{
    union
    {
        unsigned long long nValue;          // the held object's address, bit 0 set when it is on the heap
        unsigned char bHeap : 1;
    };
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_141066DF0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141066DF0()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct MemberA_141066DF0
{
    char data[0x18];

    __forceinline ~MemberA_141066DF0() { sub_0000000141070150((Array_141070150*)this); }
};
struct MemberD_141066DF0
{
    char data[0x20];

    __forceinline ~MemberD_141066DF0() { sub_000000014088F1C0((Map_14088F1C0*)((void*)this)); }
};
struct MemberE_141066DF0
{
    char data[8];

    __forceinline ~MemberE_141066DF0() { sub_00000001410686F0((char**)this); }
};
struct Base_141066DF0
{
    virtual ~Base_141066DF0() { sub_000000014106FEC0((Array_14106FEC0*)&t010); }
    char unk0x008[8];
    MemberA_141066DF0 t010;                 // 0x10
};
struct Object_141066DF0 : Base_141066DF0
{
    MemberE_141066DF0 t028;                 // 0x28
    Lock_141066DF0 t030;                    // 0x30
    char unk0x058[8];
    MemberD_141066DF0 t060;                 // 0x60
    Lock_141066DF0 t080;                    // 0x80
    char unk0x0a8[8];
    MemberD_141066DF0 t0B0;                 // 0xB0
    Lock_141066DF0 t0D0;                    // 0xD0
    Function_141066DF0 t0F8;                // 0xF8
    Function_141066DF0 t120;                // 0x120

    Object_141066DF0();
    ~Object_141066DF0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141066DF0::Object_141066DF0() {}

// 0x0000000141066DF0 thunk vdtor:Object_141066DF0
