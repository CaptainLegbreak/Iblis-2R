#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_1407FA710(void* pMemory)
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
    __forceinline bool Release() { return _InterlockedExchangeAdd(&nRefs, -1) == 1; }
};
__forceinline void Delete_1407FA710(Shared_0000000140614050* p) { p->Destroy(0); Free_1407FA710(p); }
__forceinline void FreeRef_1407FA710(void*& p) { Free_1407FA710(p); }
__forceinline void DeleteRef_1407FA710(Shared_0000000140614050* const& p) { p->Destroy(0); void* pMemory = p; FreeRef_1407FA710(pMemory); }
__forceinline void Release_1407FA710(Shared_0000000140614050* p) { if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1) Delete_1407FA710(p); }
__forceinline void ReleaseRef_1407FA710(Shared_0000000140614050*& p) { if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1) Delete_1407FA710(p); }
struct SharedRef_1407FA710
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_1407FA710() { _ReadWriteBarrier(); Release_1407FA710(pShared); }
};

struct Object_1407EF710
{
    virtual ~Object_1407EF710();   // 0x00000001407EF710
    char unk0x008[0x18];
};
struct Object_1407FA710 : Object_1407EF710
{
    SharedRef_1407FA710 t020;               // 0x20
    char unk0x028[8];
    SharedRef_1407FA710 t030;               // 0x30

    Object_1407FA710();
    ~Object_1407FA710() override {}
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_1407FA710::Object_1407FA710() {}

// 0x00000001407FA710 thunk vdtor:Object_1407FA710
