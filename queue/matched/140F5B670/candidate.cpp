#include <atomic>
#include <intrin.h>
#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;      // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags); // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140F5B670(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

struct Shared_00000001405A5060
{
    virtual void Destroy(int nFlags);
    long volatile nRefs; // 0x08

    __forceinline bool Release()
    {
        return (*(std::atomic<int>*)(&nRefs)).fetch_sub(1) == 1;
    }
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
__forceinline void Delete_140F5B670(Shared_00000001405A5060* p)
{
    p->Destroy(0);
    Free_140F5B670(p);
}
__forceinline void Release_140F5B670(Shared_00000001405A5060* p)
{
    if (p && (*(std::atomic<int>*)(&p->nRefs)).fetch_sub(1) == 1)
        Delete_140F5B670(p);
}
__forceinline void ReleaseRef_140F5B670(Shared_00000001405A5060& t)
{
    if ((*(std::atomic<int>*)(&t.nRefs)).fetch_sub(1) == 1)
        Delete_140F5B670(&t);
}
struct SharedRef_140F5B670
{
    Shared_00000001405A5060* pShared;

    __forceinline ~SharedRef_140F5B670()
    {
        _ReadWriteBarrier();
        Shared_00000001405A5060* pLast = pShared;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs)).fetch_sub(1) - 1) == 0)
        {
            pLast->Destroy(0);
            Free_140F5B670(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140F5B670
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs; // 0x08
};
struct CountedRef_140F5B670
{
    Counted_140F5B670* pCounted;

    __forceinline ~CountedRef_140F5B670()
    {
        Counted_140F5B670* pLast = pCounted;
        if (pLast && (*(std::atomic<int>*)(&pLast->nRefs)).fetch_sub(1) == 1)
            pLast->Destroy();
    }
};

struct __declspec(novtable) Base_140F5B670
{
    char unk0x008[0x18];
    CountedRef_140F5B670 t020; // 0x20
    virtual ~Base_140F5B670()
    {
    }
};
struct Object_140F5B670 : Base_140F5B670
{
    char unk0x028[8];
    SharedRef_140F5B670 t030;
    SharedRef_140F5B670 t038;
    Object_140F5B670();
    virtual ~Object_140F5B670()
    {
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140F5B670::Object_140F5B670()
{
}

// 0x0000000140F5B670 thunk vdtor:Object_140F5B670
