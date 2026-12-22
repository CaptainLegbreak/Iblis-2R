#include "D2R/Allocator.h"
#include <atomic>

// The game's shared_ptr control block.
struct RefCount_141396430
{
    virtual ~RefCount_141396430();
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
struct WeakPtr_141396430
{
    void* pObject;                          // 0x00
    RefCount_141396430* pCount;                     // 0x08

    __forceinline ~WeakPtr_141396430()
    {
        RefCount_141396430* pLast = pCount;
        if (pLast && pLast->nWeaks.fetch_sub(1) - 1 == 0)
            pLast->Delete();
    }
};
struct SharedPtr_141396430
{
    void* pObject;                          // 0x00
    RefCount_141396430* pCount;                     // 0x08

    __forceinline void Reset()
    {
        RefCount_141396430* pOld = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pOld)
            pOld->Release();
    }
    __forceinline ~SharedPtr_141396430() { if (pCount) pCount->Release(); }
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
struct Function_141396430
{
    Tagged14005F1C0 tTagged;                // 0x00
    char aStorage[0x20];                    // 0x08

    __forceinline ~Function_141396430()
    {
        Held_140064BE0* pHeld = tTagged.bHeap ? (Held_140064BE0*)(tTagged.nValue & ~1ull) : (Held_140064BE0*)&tTagged;
        if (pHeld)
        {
            pHeld->Destroy(0);
            sub_000000014005F1C0(&tTagged);
        }
    }
};
struct Object_141396430
{
    SharedPtr_141396430 tCallback;          // 0x08
    WeakPtr_141396430 t018;                 // 0x18

    Object_141396430();
    virtual ~Object_141396430() { Close(); }
    __forceinline void Close()
    {
        ((Function_141396430*)tCallback.pObject)->~Function_141396430();
        tCallback.Reset();
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_141396430::Object_141396430() {}

// 0x0000000141396430 thunk vdtor:Object_141396430
