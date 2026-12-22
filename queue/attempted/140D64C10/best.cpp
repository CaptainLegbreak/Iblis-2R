#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_140D64C10
{
    virtual ~RefCount_140D64C10();
    virtual void Vf1();
    virtual void Destroy();                 // slot 2: destroys the object
    virtual void Delete();                  // slot 3: deletes this block
    std::atomic<int> nUses;                 // 0x08
    std::atomic<int> nWeaks;                // 0x0C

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
struct SharedPtr_140D64C10
{
    void* pObject;                          // 0x00
    RefCount_140D64C10* pCount;                     // 0x08

    __forceinline ~SharedPtr_140D64C10() { RefCount_140D64C10* p = pCount; if (p) { if (p->nUses.fetch_sub(1) == 1) { DestroyAll(p); } } }
    __declspec(noinline) static void Never();
    __forceinline static void DestroyAll(RefCount_140D64C10*& r) { r->Destroy(); if (r->nWeaks.fetch_sub(1) - 1 == 0) r->Delete(); }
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
struct Function_140D64C10
{
    union { Tagged14005F1C0 tTagged; char aAll[0x38]; };

    __forceinline Held_140064BE0* Heap() const { return (Held_140064BE0*)(tTagged.nValue & ~1ull); }
    __forceinline ~Function_140D64C10() { Held_140064BE0* p = tTagged.bHeap ? Heap() : (Held_140064BE0*)aAll; if (p) { p->Destroy(0); sub_000000014005F1C0(&tTagged); } }
};
struct Object_140D64C10
{
    char unk0x000[0x10];
    SharedPtr_140D64C10 t010;               // 0x10
    char unk0x020[0x10];
    Function_140D64C10 t030;                // 0x30
    Function_140D64C10 t068;                // 0x68
    Function_140D64C10 t0A0;                // 0xA0

};

// makes the compiler emit the deleting destructor (a helper: not compared)
void Delete_140D64C10(Object_140D64C10* pObject)
{
    delete pObject;
}

// 0x0000000140D64C10 thunk vdtor:Object_140D64C10
