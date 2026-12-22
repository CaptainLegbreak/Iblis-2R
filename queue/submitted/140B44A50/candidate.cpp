#include "D2R/Allocator.h"

struct Table_140B33910;
void sub_0000000140B33910(Table_140B33910* pTable);   // 0x0000000140B33910

extern "C" void _mm_pause();
#pragma intrinsic(_mm_pause)

struct Allocator_140B44A50
{
    virtual void Vf0();
    virtual void Vf1();
    virtual void Vf2();
    virtual void Vf3();
    virtual void Free(void* pMemory);
};

struct MemberTable_140B44A50
{
    char data[0x30];

    __forceinline ~MemberTable_140B44A50() { sub_0000000140B33910((Table_140B33910*)this); }
};

// A block and the allocator it came from.
struct Block_140B44A50
{
    Allocator_140B44A50* pAllocator;        // 0x00
    void* pMemory;                          // 0x08
    char unk0x10[8];

    __forceinline ~Block_140B44A50() { pAllocator->Free(pMemory); }
};
// Counts the jobs still running; its destructor waits for the last one.
struct Pending_140B44A50
{
    void* volatile pPending;                // 0x00
    char unk0x08[0x10];

    __forceinline ~Pending_140B44A50()
    {
        while (pPending)
            _mm_pause();
    }
};
struct Base_140B44A50
{
    virtual ~Base_140B44A50() {}
};
struct Object_140B44A50 : Base_140B44A50
{
    char unk0x008[0x18];
    Block_140B44A50 a020;                   // 0x020
    Block_140B44A50 a038;                   // 0x038
    Block_140B44A50 a050;                   // 0x050
    Block_140B44A50 a068;                   // 0x068
    MemberTable_140B44A50 t080;             // 0x080
    char unk0x0b0[0x48];
    Pending_140B44A50 t0F8;                 // 0x0F8
    MemberTable_140B44A50 t110;             // 0x110

    Object_140B44A50();
    ~Object_140B44A50() override { sub_0000000140B45540(); }
    void sub_0000000140B45540();            // 0x0000000140B45540
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140B44A50::Object_140B44A50() {}

// 0x0000000140B44A50 thunk vdtor:Object_140B44A50
