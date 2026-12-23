#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FC6FE0(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_140FC6FE0
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FC6FE0()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FC6FE0(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140FC6FE0
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct CountedRef_140FC6FE0
{
    Counted_140FC6FE0* pCounted;

    __forceinline ~CountedRef_140FC6FE0()
    {
        Counted_140FC6FE0* pLast = pCounted;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
void sub_0000000140FC70E0();   // 0x0000000140FC70E0

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
struct Handle_0000000140FA82B0;
void sub_0000000140FA8140(Handle_0000000140FA82B0* pHolder);   // 0x0000000140FA8140

struct Source_140FC6FE0
{
    char unk0x000[0x48];
    char tListeners[8];                     // 0x48
};
struct Holder_140FC6FE0
{
    Source_140FC6FE0* pSource;

    __forceinline ~Holder_140FC6FE0() { sub_0000000140FA8140((Handle_0000000140FA82B0*)this); }
};

struct Object_140FC6FE0
{
    char unk0x008[0x18];
    CountedRef_140FC6FE0 t020;              // 0x20
    char unk0x028[8];
    SharedRef_140FC6FE0 t030;               // 0x30
    char unk0x038[8];
    Holder_140FC6FE0 tSource;               // 0x40

    Object_140FC6FE0();
    virtual ~Object_140FC6FE0() { StopListening(); }
    __forceinline void StopListening()
    {
        _ReadWriteBarrier();
        Source_140FC6FE0* pSource = tSource.pSource;
        if (pSource)
        {
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140FC70E0;
            tDelegate.pObject = sub_00000001403264A0(this);
            sub_00000001409443A0(pSource->tListeners, &tDelegate);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FC6FE0::Object_140FC6FE0() {}

// 0x0000000140FC6FE0 thunk vdtor:Object_140FC6FE0
