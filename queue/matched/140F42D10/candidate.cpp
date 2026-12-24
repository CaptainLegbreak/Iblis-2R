#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F42D10(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs;                    // 0x08
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
struct SharedRef_140F42D10
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F42D10()
    {
        _ReadWriteBarrier();
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140F42D10(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140F42D10
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct CountedRef_140F42D10
{
    Counted_140F42D10* pCounted;

    __forceinline ~CountedRef_140F42D10()
    {
        Counted_140F42D10* pLast = pCounted;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
void sub_0000000140F42E10();   // 0x0000000140F42E10

// An object paired with the function to call on it.
struct Delegate_140F319A0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001408D2A70(void* pListeners, Delegate_140F319A0* pDelegate);   // 0x00000001408D2A70
struct Handle_0000000140F23F80;
void sub_0000000140F23E10(Handle_0000000140F23F80* pHolder);   // 0x0000000140F23E10

struct Source_140F42D10
{
    char unk0x000[0x48];
    char tListeners[8];                     // 0x48
};
struct Holder_140F42D10
{
    Source_140F42D10* pSource;

    __forceinline ~Holder_140F42D10() { sub_0000000140F23E10((Handle_0000000140F23F80*)this); }
};

struct Object_140F42D10
{
    char unk0x008[0x18];
    CountedRef_140F42D10 t020;              // 0x20
    char unk0x028[8];
    SharedRef_140F42D10 t030;               // 0x30
    char unk0x038[8];
    Holder_140F42D10 tSource;               // 0x40

    Object_140F42D10();
    virtual ~Object_140F42D10() { StopListening(); }
    __forceinline void StopListening()
    {
        _ReadWriteBarrier();
        Source_140F42D10* pSource = tSource.pSource;
        if (pSource)
        {
            Delegate_140F319A0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140F42E10;
            tDelegate.pObject = sub_00000001402DCFB0(this);
            sub_00000001408D2A70(pSource->tListeners, &tDelegate);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F42D10::Object_140F42D10() {}

// 0x0000000140F42D10 thunk vdtor:Object_140F42D10
