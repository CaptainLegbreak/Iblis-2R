#include <atomic>

struct CRITICAL_SECTION
{
    char aUnknown[0x28];
};
extern "C" __declspec(dllimport) void DeleteCriticalSection(CRITICAL_SECTION* pLock);
typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook

extern void* g_00000001416C5C90[];   // 0x00000001416C5C90

void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0
class Object_140EF8280;
struct Arg_140EF8280;
void sub_0000000140EF8280(Object_140EF8280* pObject, Arg_140EF8280* pArg);   // 0x0000000140EF8280

struct Delegate_140EFB8F0
{
    void* pObject;                          // 0x00
    void (*pfnCall)(Object_140EF8280*, Arg_140EF8280*);                 // 0x08
};
struct Event_140EFB8F0;
Event_140EFB8F0* sub_0000000140EFB8F0(Event_140EFB8F0* pThis, const Delegate_140EFB8F0* pHandler);   // 0x0000000140EFB8F0

struct Owner_F79DD0;
void sub_0000000140EF5AA0(Owner_F79DD0* p);   // 0x0000000140EF5AA0
struct RefArray_140778900;
void sub_0000000140778900(RefArray_140778900* pArray);   // 0x0000000140778900
struct Object_0000000140F1EC40;
void sub_0000000140F1EC40(Object_0000000140F1EC40* pThis);   // 0x0000000140F1EC40

struct Shared_140EF7B80
{
    virtual void Destroy(int nFlags);
    std::atomic<int> nRefs;   // 0x08
};

static __forceinline void Free_140EF7B80_(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}

struct Object_140EF7B20
{
    const void* pVtbl;                      // 0x000
    char unk0x008[0x150 - 0x008];
    char tRefs[0x160 - 0x150];              // 0x150
    char tFirst[0x1C8 - 0x160];             // 0x160
    char tEvent[0x1E0 - 0x1C8];             // 0x1C8
    Shared_140EF7B80* pOwned;               // 0x1E0
    void* pMemory;                          // 0x1E8
    char unk0x1F0[0x200 - 0x1F0];
    Shared_140EF7B80* pShared;              // 0x200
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

static __forceinline void Unhook(Object_140EF7B20* pThis)
{
    Delegate_140EFB8F0 tHandler;
    tHandler.pfnCall = sub_0000000140EF8280;
    tHandler.pObject = sub_00000001402DCFB0(pThis);
    sub_0000000140EFB8F0((Event_140EFB8F0*)pThis->tEvent, &tHandler);
}

// The destructor: unhooks this object's handler from the event, destroys what it owns, frees its buffers, deletes its lock,
// drops the shared object, destroys its members and runs the base destructor.
// 0x0000000140EF7B80
void sub_0000000140EF7B80(Object_140EF7B20* pThis)
{
    pThis->pVtbl = g_00000001416C5C90;
    Unhook(pThis);
    if (Shared_140EF7B80* pOwned = pThis->pOwned)
    {
        pOwned->Destroy(0);
        Free_140EF7B80_(pOwned);
    }
    if (pThis->pMemory)
        Free_140EF7B80_(pThis->pMemory);
    if (pThis->pBufferD)
    {
        Free_140EF7B80_(pThis->pBufferD);
        pThis->pBufferD = 0;
    }
    if (pThis->pBufferC)
    {
        Free_140EF7B80_(pThis->pBufferC);
        pThis->pBufferC = 0;
    }
    if (pThis->pBufferB)
    {
        Free_140EF7B80_(pThis->pBufferB);
        pThis->pBufferB = 0;
    }
    if (pThis->pBufferA)
    {
        Free_140EF7B80_(pThis->pBufferA);
        pThis->pBufferA = 0;
    }
    DeleteCriticalSection(&pThis->tLock);
    Shared_140EF7B80* pShared = pThis->pShared;
    if (pShared && pShared->nRefs-- == 1)
    {
        pShared->Destroy(0);
        Free_140EF7B80_(pShared);
    }
    sub_0000000140EF5AA0((Owner_F79DD0*)pThis->tFirst);
    sub_0000000140778900((RefArray_140778900*)pThis->tRefs);
    sub_0000000140F1EC40((Object_0000000140F1EC40*)pThis);
}
