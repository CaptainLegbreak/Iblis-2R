#include <atomic>
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001416C5D28[];   // 0x00000001416C5D28

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
class Object_140EFAB00;
struct Arg_140EFAB00;
void sub_0000000140EFAB00(Object_140EFAB00* pObject, Arg_140EFAB00* pArg);   // 0x0000000140EFAB00

struct Delegate_140EFB8F0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(Object_140EFAB00*, Arg_140EFAB00*);                 // 0x08
};
struct Event_140EFB8F0;
Event_140EFB8F0* sub_0000000140EFB8F0(Event_140EFB8F0* pThis, const Delegate_140EFB8F0* pHandler);   // 0x0000000140EFB8F0

struct Owner_F79DD0;
void sub_0000000140EF5AA0(Owner_F79DD0* p);   // 0x0000000140EF5AA0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40

struct Shared_140EFA7F0
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

static __forceinline void Free_140EFA7F0_(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct Object_140EFA790
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x148 - 0x008];
    char tRefs[0x158 - 0x148];              // 0x148
    char tFirst[0x1C0 - 0x158];             // 0x158
    char tEvent[0x1D8 - 0x1C0];             // 0x1C0
    char tSecond[0x278 - 0x1D8];            // 0x1D8
    Shared_140EFA7F0* pShared;              // 0x278
    char unk0x280[0x288 - 0x280];
    void* pBufferA;                         // 0x288
    char unk0x290[0x2A0 - 0x290];
    void* pBufferB;                         // 0x2A0
};

static __forceinline void Unhook(Object_140EFA790* pThis)
{
    Delegate_140EFB8F0 tHandler;
    tHandler.pfnCall = sub_0000000140EFAB00;
    tHandler.pObject = sub_00000001402DCFB0(pThis);
    sub_0000000140EFB8F0((Event_140EFB8F0*)pThis->tEvent, &tHandler);
}

// The destructor: unhooks this object's handler from the event, frees its two buffers, drops the shared object
// (destroying and freeing it on the last reference), destroys its members and runs the base destructor.
// 0x0000000140EFA7F0
void sub_0000000140EFA7F0(Object_140EFA790* pThis)
{
    pThis->pVtbl = g_00000001416C5D28;
    Unhook(pThis);
    if (pThis->pBufferB)
    {
        Free_140EFA7F0_(pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    if (pThis->pBufferA)
    {
        Free_140EFA7F0_(pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    Shared_140EFA7F0* pShared = pThis->pShared;
    if (pShared && pShared->nRefs-- == 1)
    {
        pShared->Destroy(0);
        Free_140EFA7F0_(pShared);
    }
    sub_0000000140EF5AA0((Owner_F79DD0*)pThis->tSecond);
    sub_0000000140EF5AA0((Owner_F79DD0*)pThis->tFirst);
    sub_0000000140778900((RefArray_140778900*)pThis->tRefs);
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
