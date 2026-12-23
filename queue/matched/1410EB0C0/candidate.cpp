#include "D2R/Allocator.h"

extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void* lpCriticalSection);

struct Array_1410F4430;
void sub_00000001410F4430(Array_1410F4430* pArray);   // 0x00000001410F4430
struct Array_1410F41A0;
void sub_00000001410F41A0(Array_1410F41A0* pArray);   // 0x00000001410F41A0
struct Map_140900760;
void sub_0000000140900760(Map_140900760* pMap);   // 0x0000000140900760
void sub_00000001410EC9D0(char** ppObject);   // 0x00000001410EC9D0

struct Lock_1410EB0C0
{
    char tSection[40];

    __forceinline ~Lock_1410EB0C0() { DeleteCriticalSection(tSection); }
};
struct Held_140064BE0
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
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A bound function: the held object sits inside, or on the heap when bit 0 is set.
struct Function_1410EB0C0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1410EB0C0()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct MemberA_1410EB0C0
{
    char data[0x18];

    __forceinline ~MemberA_1410EB0C0() { sub_00000001410F4430((Array_1410F4430*)this); }
};
struct MemberD_1410EB0C0
{
    char data[0x20];

    __forceinline ~MemberD_1410EB0C0() { sub_0000000140900760((Map_140900760*)((void*)this)); }
};
struct MemberE_1410EB0C0
{
    char data[8];

    __forceinline ~MemberE_1410EB0C0() { sub_00000001410EC9D0((char**)this); }
};
struct Base_1410EB0C0
{
    virtual ~Base_1410EB0C0() { sub_00000001410F41A0((Array_1410F41A0*)&t010); }
    char unk0x008[8];
    MemberA_1410EB0C0 t010;                 // 0x10
};
struct Object_1410EB0C0 : Base_1410EB0C0
{
    MemberE_1410EB0C0 t028;                 // 0x28
    Lock_1410EB0C0 t030;                    // 0x30
    char unk0x058[8];
    MemberD_1410EB0C0 t060;                 // 0x60
    Lock_1410EB0C0 t080;                    // 0x80
    char unk0x0a8[8];
    MemberD_1410EB0C0 t0B0;                 // 0xB0
    Lock_1410EB0C0 t0D0;                    // 0xD0
    Function_1410EB0C0 t0F8;                // 0xF8
    Function_1410EB0C0 t120;                // 0x120

    Object_1410EB0C0();
    ~Object_1410EB0C0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1410EB0C0::Object_1410EB0C0() {}

// 0x00000001410EB0C0 thunk vdtor:Object_1410EB0C0
