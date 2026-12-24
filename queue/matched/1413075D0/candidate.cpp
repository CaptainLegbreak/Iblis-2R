#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_1413075D0
{
    virtual ~RefCount_1413075D0();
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
struct WeakPtr_1413075D0
{
    void* pObject;                          // 0x00
    RefCount_1413075D0* pCount;                     // 0x08

    __forceinline ~WeakPtr_1413075D0()
    {
        RefCount_1413075D0* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_1413075D0
{
    void* pObject;                          // 0x00
    RefCount_1413075D0* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_1413075D0* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_1413075D0() { if (pCount) pCount->Release(); }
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
struct Function_1413075D0
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_1413075D0()
    {
        Held_14005FCE0* pHeld = tTagged.bHeap ? (Held_14005FCE0*)(tTagged.nValue & ~1ull) : (Held_14005FCE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005EF70(&tTagged);
        }
    }
};
struct Object_1413075D0
{
    SharedPtr_1413075D0 tCallback;          // 0x08
    WeakPtr_1413075D0 t018;                 // 0x18

    Object_1413075D0();
    virtual ~Object_1413075D0() { Close(); }
    __forceinline void Close()
    {
        ((Function_1413075D0*)tCallback.pObject)->~Function_1413075D0();
        tCallback.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1413075D0::Object_1413075D0() {}

// 0x00000001413075D0 thunk vdtor:Object_1413075D0
