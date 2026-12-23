#include <atomic>

struct CRITICAL_SECTION
{
    char aUnknown[0x28];
};
extern "C" __declspec(dllimport) void DeleteCriticalSection(CRITICAL_SECTION* pLock);
typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001417B32A0[];   // 0x00000001417B32A0

void* sub_00000001403264A0(void* pValue);   // 0x00000001403264A0
class Object_140F7C5B0;
struct Arg_140F7C5B0;
void sub_0000000140F7C5B0(Object_140F7C5B0* pObject, Arg_140F7C5B0* pArg);   // 0x0000000140F7C5B0

struct Delegate_140F7FC20
{
    void* pObject;                          // 0x00
    void (*pfnCall)(Object_140F7C5B0*, Arg_140F7C5B0*);                 // 0x08
};
struct Event_140F7FC20;
Event_140F7FC20* sub_0000000140F7FC20(Event_140F7FC20* pThis, const Delegate_140F7FC20* pHandler);   // 0x0000000140F7FC20

struct Owner_F79DD0;
void sub_0000000140F79DD0(Owner_F79DD0* p);   // 0x0000000140F79DD0
struct RefArray_1407E9A20;
void sub_00000001407E9A20(RefArray_1407E9A20* pArray);   // 0x00000001407E9A20
struct Object_0000000140FA2F70;
void sub_0000000140FA2F70(Object_0000000140FA2F70* pThis);   // 0x0000000140FA2F70

struct Shared_140F7BEB0
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

static __forceinline void Free_140F7BEB0_(void* p)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(p, 0);
    else
        sub_00000001407E3030(p, 0);
}

struct Object_140F7BE50
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x150 - 0x008];
    char tRefs[0x160 - 0x150];              // 0x150
    char tFirst[0x1C8 - 0x160];             // 0x160
    char tEvent[0x1E0 - 0x1C8];             // 0x1C8
    Shared_140F7BEB0* pOwned;               // 0x1E0
    void* pMemory;                          // 0x1E8
    char unk0x1F0[0x200 - 0x1F0];
    Shared_140F7BEB0* pShared;              // 0x200
    char unk0x208[0x210 - 0x208];
    CRITICAL_SECTION tLock;                 // 0x210
    void* pBufferA;                         // 0x238
    char unk0x240[0x250 - 0x240];
    void* pBufferB;                         // 0x250
    char unk0x258[0x268 - 0x258];
    void* pBufferC;                         // 0x268
    char unk0x270[0x280 - 0x270];
    void* pBufferD;                         // 0x280
};

static __forceinline void Unhook(Object_140F7BE50* pThis)
{
    Delegate_140F7FC20 tHandler;
    tHandler.pfnCall = sub_0000000140F7C5B0;
    tHandler.pObject = sub_00000001403264A0(pThis);
    sub_0000000140F7FC20((Event_140F7FC20*)pThis->tEvent, &tHandler);
}

// The destructor: unhooks this object's handler from the event, destroys what it owns, frees its buffers, deletes its lock,
// drops the shared object, destroys its members and runs the base destructor.
// 0x0000000140F7BEB0
void sub_0000000140F7BEB0(Object_140F7BE50* pThis)
{
    pThis->pVtbl = g_00000001417B32A0;
    Unhook(pThis);
    if (Shared_140F7BEB0* pOwned = pThis->pOwned)
    {
        pOwned->Destroy(0);
        Free_140F7BEB0_(pOwned);
    }
    if (pThis->pMemory)
        Free_140F7BEB0_(pThis->pMemory);
    if (pThis->pBufferD)
    {
        Free_140F7BEB0_(pThis->pBufferD);
        pThis->pBufferD = 0;
    }
    if (pThis->pBufferC)
    {
        Free_140F7BEB0_(pThis->pBufferC);
        pThis->pBufferC = 0;
    }
    if (pThis->pBufferB)
    {
        Free_140F7BEB0_(pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    if (pThis->pBufferA)
    {
        Free_140F7BEB0_(pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    DeleteCriticalSection(&pThis->tLock);
    Shared_140F7BEB0* pShared = pThis->pShared;
    if (pShared && pShared->nRefs-- == 1)
    {
        pShared->Destroy(0);
        Free_140F7BEB0_(pShared);
    }
    sub_0000000140F79DD0((Owner_F79DD0*)pThis->tFirst);
    sub_00000001407E9A20((RefArray_1407E9A20*)pThis->tRefs);
    sub_0000000140FA2F70((Object_0000000140FA2F70*)pThis);
}
