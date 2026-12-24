#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
extern void* g_0000000141668800[];   // 0x0000000141668800

struct RefCounted_140776BE0
{
    virtual void Destruct(int nFlags);
    std::atomic<int> nRefCount;                // 0x08
};

// A counted reference: the last release destructs the object and frees it through the free hook.
struct Ref_140776BE0
{
    RefCounted_140776BE0* pObject;

    ~Ref_140776BE0()
    {
        RefCounted_140776BE0* p = pObject;
        if (p && p->nRefCount-- == 1)
        {
            p->Destruct(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(p, 0);
            else
                sub_0000000140771F10(p, 0);
        }
    }
};

struct Object_140776BE0
{
    const void* pVtbl;                      // 0x00
    Ref_140776BE0 tFirst;                   // 0x08
    char unk0x10[0x30 - 0x10];
    Ref_140776BE0 tSecond;                  // 0x30
};

// Destructor: releases the references at 0x30 and 0x08.
// 0x0000000140776BE0
void sub_0000000140776BE0(Object_140776BE0* pThis)
{
    pThis->pVtbl = g_0000000141668800;
    pThis->tSecond.~Ref_140776BE0();
    pThis->tFirst.~Ref_140776BE0();
}
