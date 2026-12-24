#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407895F0(void* pMemory)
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
    __forceinline bool Release() { return _InterlockedExchangeAdd(&nRefs, -1) == 1; }
};
__forceinline void Delete_1407895F0(Shared_00000001405A5060* p) { p->Destroy(0); Free_1407895F0(p); }
__forceinline void FreeRef_1407895F0(void*& p) { Free_1407895F0(p); }
__forceinline void DeleteRef_1407895F0(Shared_00000001405A5060* const& p) { p->Destroy(0); void* pMemory = p; FreeRef_1407895F0(pMemory); }
__forceinline void Release_1407895F0(Shared_00000001405A5060* p) { if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1) Delete_1407895F0(p); }
__forceinline void ReleaseRef_1407895F0(Shared_00000001405A5060*& p) { if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1) Delete_1407895F0(p); }
struct SharedRef_1407895F0
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_1407895F0() { _ReadWriteBarrier(); Release_1407895F0(pShared); }
};

struct Object_14077E5F0
{
    virtual ~Object_14077E5F0();   // 0x000000014077E5F0
    char unk0x008[0x18];
};
struct Object_1407895F0 : Object_14077E5F0
{
    SharedRef_1407895F0 t020;               // 0x20
    char unk0x028[8];
    SharedRef_1407895F0 t030;               // 0x30

    Object_1407895F0();
    ~Object_1407895F0() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1407895F0::Object_1407895F0() {}

// 0x00000001407895F0 thunk vdtor:Object_1407895F0
