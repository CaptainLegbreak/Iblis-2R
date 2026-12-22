// A class whose destructor frees its buffer through the engine's free hook and drops its reference to a shared
// object (destroying and freeing it on the last reference). The judge compares its compiler-made deleting destructor.
#include "D2R/Allocator.h"

extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

typedef void (*Free_0000000140808FE0)(void* pMemory, int nFlags);
extern Free_0000000140808FE0 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called as the free hook's fallback with the hook's (pointer, flags) arguments

inline void HookFree_140F15610(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_140F15610
{
    virtual ~Shared_140F15610();
    long nRefs;                             // 0x08
};

struct SharedPtr_140F15610
{
    Shared_140F15610* pShared;

    ~SharedPtr_140F15610()
    {
        Shared_140F15610* pRef = pShared;
        if (pRef && _InterlockedExchangeAdd(&pRef->nRefs, -1) == 1)
        {
            pRef->~Shared_140F15610();
            HookFree_140F15610(pRef);
        }
    }
};

struct Buffer_140F15610
{
    void* pData;

    ~Buffer_140F15610()
    {
        if (pData)
            HookFree_140F15610(pData);
        pData = 0;
    }
};

struct Object_140F15610
{
    Object_140F15610();
    virtual ~Object_140F15610() {}
    virtual void Slot1();   // 0x0000000140F15CB0

    char pad08[0x10];
    SharedPtr_140F15610 tShared;            // 0x18
    char pad20[0x08];
    Buffer_140F15610 tBuffer;               // 0x28
};

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Object_140F15610::Object_140F15610() {}

// 0x0000000140F15610 thunk vdtor:Object_140F15610
