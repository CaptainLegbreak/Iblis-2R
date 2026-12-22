#include <atomic>
#include <intrin.h>
#include "D2R/Allocator.h"
#include <intrin.h>

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;      // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags); // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

__forceinline void Free_140FDF940(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

struct Shared_0000000140614050
{
    virtual void Destroy(int nFlags);
    long volatile nRefs; // 0x08

    __forceinline bool Release()
    {
        return (*(std::atomic<int>*)(&nRefs)).fetch_sub(1) == 1;
    }
};
// non-original: the barrier keeps the pointer's load below the vtable store, as the image has it.
__forceinline void Delete_140FDF940(Shared_0000000140614050* p)
{
    p->Destroy(0);
    Free_140FDF940(p);
}
__forceinline void Release_140FDF940(Shared_0000000140614050* p)
{
    if (p && (*(std::atomic<int>*)(&p->nRefs)).fetch_sub(1) == 1)
        Delete_140FDF940(p);
}
__forceinline void ReleaseRef_140FDF940(Shared_0000000140614050& t)
{
    if ((*(std::atomic<int>*)(&t.nRefs)).fetch_sub(1) == 1)
        Delete_140FDF940(&t);
}
struct SharedRef_140FDF940
{
    Shared_0000000140614050* pShared;

    __forceinline ~SharedRef_140FDF940()
    {
        _ReadWriteBarrier();
        Shared_0000000140614050* pLast = pShared;
        if (pLast && ((*(std::atomic<int>*)(&pLast->nRefs)).fetch_sub(1) - 1) == 0)
        {
            pLast->Destroy(0);
            Free_140FDF940(pLast);
        }
    }
};
// An object with a reference count; the last release destroys it.
struct Counted_140FDF940
{
    virtual void Vf0();
    virtual void Destroy();
    long volatile nRefs; // 0x08
};
struct CountedRef_140FDF940
{
    Counted_140FDF940* pCounted;

    __forceinline ~CountedRef_140FDF940()
    {
        Counted_140FDF940* pLast = pCounted;
        if (pLast && (*(std::atomic<int>*)(&pLast->nRefs)).fetch_sub(1) == 1)
            pLast->Destroy();
    }
};

struct __declspec(novtable) Base_140FDF940
{
    char unk0x008[0x18];
    CountedRef_140FDF940 t020; // 0x20
    virtual ~Base_140FDF940()
    {
    }
};
struct Object_140FDF940 : Base_140FDF940
{
    char unk0x028[8];
    SharedRef_140FDF940 t030;
    SharedRef_140FDF940 t038;
    Object_140FDF940();
    virtual ~Object_140FDF940()
    {
    }
};

// the constructor makes the compiler emit the vtable and the deleting destructor (a helper: not compared)
Object_140FDF940::Object_140FDF940()
{
}

// 0x0000000140FDF940 thunk vdtor:Object_140FDF940
