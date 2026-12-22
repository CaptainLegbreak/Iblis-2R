#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FBE0E0(void* pMemory)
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
struct SharedRef_140FBE0E0
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FBE0E0()
    {
        Shared_0000000140614050* pLast = pShared;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
        {
            pLast->Destroy(0);
            Free_140FBE0E0(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140FBE0E0
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs;                    // 0x08
};
struct CountedRef_140FBE0E0
{
    Counted_140FBE0E0* pCounted;

    __forceinline ~CountedRef_140FBE0E0()
    {
        Counted_140FBE0E0* pLast = pCounted;
        if (pLast && _InterlockedExchangeAdd(&pLast->nRefs, -1) == 1)
            pLast->Destroy();
    }
};

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0

// An object paired with the function to call on it.
struct Delegate_140FB5CD0
{
    void* pObject;                          // 0x00
    void (*pfnCallback)();                  // 0x08
};
void sub_00000001409443A0(void* pListeners, Delegate_140FB5CD0* pDelegate);   // 0x00000001409443A0
void sub_0000000140FBE220();   // 0x0000000140FBE220
struct Holder_140F9BD20;
void sub_0000000140F9BD20(Holder_140F9BD20* pHolder);   // 0x0000000140F9BD20

struct Source_140FBE0E0
{
    char unk0x000[0x40];
    char tListeners[8];                     // 0x40
};
struct Holder_140FBE0E0
{
    Source_140FBE0E0* pSource;

    __forceinline ~Holder_140FBE0E0() { sub_0000000140F9BD20((Holder_140F9BD20*)this); }
};

struct Object_140FBE0E0
{
    char unk0x008[0x18];
    CountedRef_140FBE0E0 t020;              // 0x20
    char unk0x028[8];
    SharedRef_140FBE0E0 t030;               // 0x30
    Holder_140FBE0E0 tSource;               // 0x38
    char unk0x040[8];
    SharedRef_140FBE0E0 t048;               // 0x48

    Object_140FBE0E0();
    virtual ~Object_140FBE0E0() { StopListening(); }
    __forceinline void StopListening()
    {
        _ReadWriteBarrier();
        Source_140FBE0E0* pSource = tSource.pSource;
        if (pSource)
        {
            Delegate_140FB5CD0 tDelegate;
            tDelegate.pfnCallback = sub_0000000140FBE220;
            tDelegate.pObject = sub_00000001403264A0(this);
            sub_00000001409443A0(pSource->tListeners, &tDelegate);
        }
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FBE0E0::Object_140FBE0E0() {}

// 0x0000000140FBE0E0 thunk vdtor:Object_140FBE0E0
