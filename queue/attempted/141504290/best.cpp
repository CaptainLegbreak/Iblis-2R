#include "D2R/Allocator.h"
#include <atomic>
#include <intrin.h>

// The game's shared_ptr control block.
struct RefCount_141504290
{
    virtual ~RefCount_141504290();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

    __forceinline bool ReleaseUse() { return nUses.fetch_sub(1) == 1; }
    __forceinline void ReleaseWeak() { if (nWeaks.fetch_sub(1) - 1 == 0) Delete(); }
    __forceinline void Release()
    {
        if (nUses.fetch_sub(1) == 1)
        {
            Destroy();
            if (nWeaks.fetch_sub(1) - 1 == 0)
                Delete();
        }
    }
};
__forceinline void ReleaseCount_141504290(RefCount_141504290* p) { if (p) p->Release(); }
__forceinline void DestroyCount_141504290(RefCount_141504290* p) { p->Destroy(); if (p->nWeaks.fetch_sub(1) - 1 == 0) p->Delete(); }
struct SharedPtr_141504290
{
    void* pObject;                          // 0x00
    RefCount_141504290* pCount;                     // 0x08

    __forceinline ~SharedPtr_141504290() { RefCount_141504290* p = pCount; _ReadWriteBarrier(); if (p) p->Release(); } 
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
struct Function_141504290
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141504290()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct Object_141504290
{
    char unk0x008[0x18];
    SharedPtr_141504290 t020;               // 0x20
    char unk0x030[0x30];
    Function_141504290 t060;                // 0x60
    Function_141504290 t088;                // 0x88

    Object_141504290();
    virtual ~Object_141504290() { sub_00000001415043A0(); }
    void sub_00000001415043A0();            // 0x00000001415043A0
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141504290::Object_141504290() {}

// 0x0000000141504290 thunk vdtor:Object_141504290
