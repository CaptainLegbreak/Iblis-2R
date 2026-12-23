#include <atomic>
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001417B3338[];   // 0x00000001417B3338

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
class Object_140F7EE30;
struct Arg_140F7EE30;
void sub_0000000140F7EE30(Object_140F7EE30* pObject, Arg_140F7EE30* pArg);   // 0x0000000140F7EE30

struct Delegate_140F7FC20
{
    void* pObject;                          // 0x00
    void (*pfnCall)(Object_140F7EE30*, Arg_140F7EE30*);                 // 0x08
};
struct Event_140F7FC20;
Event_140F7FC20* sub_0000000140F7FC20(Event_140F7FC20* pThis, const Delegate_140F7FC20* pHandler);   // 0x0000000140F7FC20

struct Owner_F79DD0;
void sub_0000000140F79DD0(Owner_F79DD0* p);   // 0x0000000140F79DD0
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

struct Shared_140F7EB20
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

static __forceinline void Free_140F7EB20_(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct Object_140F7EAC0
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x148 - 0x008];
    char tRefs[0x158 - 0x148];              // 0x148
    char tFirst[0x1C0 - 0x158];             // 0x158
    char tEvent[0x1D8 - 0x1C0];             // 0x1C0
    char tSecond[0x278 - 0x1D8];            // 0x1D8
    Shared_140F7EB20* pShared;              // 0x278
    char unk0x280[0x288 - 0x280];
    void* pBufferA;                         // 0x288
    char unk0x290[0x2A0 - 0x290];
    void* pBufferB;                         // 0x2A0
};

static __forceinline void Unhook(Object_140F7EAC0* pThis)
{
    Delegate_140F7FC20 tHandler;
    tHandler.pfnCall = sub_0000000140F7EE30;
    tHandler.pObject = sub_00000001403264A0(pThis);
    sub_0000000140F7FC20((Event_140F7FC20*)pThis->tEvent, &tHandler);
}

// The destructor: unhooks this object's handler from the event, frees its two buffers, drops the shared object
// (destroying and freeing it on the last reference), destroys its members and runs the base destructor.
// 0x0000000140F7EB20
void sub_0000000140F7EB20(Object_140F7EAC0* pThis)
{
    pThis->pVtbl = g_00000001417B3338;
    Unhook(pThis);
    if (pThis->pBufferB)
    {
        Free_140F7EB20_(pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    if (pThis->pBufferA)
    {
        Free_140F7EB20_(pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    Shared_140F7EB20* pShared = pThis->pShared;
    if (pShared && pShared->nRefs-- == 1)
    {
        pShared->Destroy(0);
        Free_140F7EB20_(pShared);
    }
    sub_0000000140F79DD0((Owner_F79DD0*)pThis->tSecond);
    sub_0000000140F79DD0((Owner_F79DD0*)pThis->tFirst);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tRefs);
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
