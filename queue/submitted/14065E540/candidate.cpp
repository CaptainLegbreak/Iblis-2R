// iblis: std:c++17
extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Step_14007A5A0;
void* sub_000000014007A5A0(unsigned int nKey);   // 0x000000014007A5A0
void sub_000000014007A460(int nId);   // 0x000000014007A460

// A step that waits, by its id; it owns the callback under that id.
struct Handle_14007A460
{
    int nId;                                // 0x00

    __forceinline Handle_14007A460() : nId(0) {}
    __forceinline explicit Handle_14007A460(int n) : nId(n) {}
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_14007A460(Handle_14007A460&& tOther) : nId(tOther.Detach()) {}
    __forceinline ~Handle_14007A460() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_000000014007A460(nOld);
    }
    __forceinline Handle_14007A460& operator=(Handle_14007A460&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_14007A460 TakeNext();
    __forceinline Handle_14007A460& Append(Handle_14007A460&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_14007A5A0
{
    char aCallback[0x28];                   // 0x00
    Handle_14007A460 tNext;                 // 0x28
};
__forceinline Handle_14007A460 Handle_14007A460::TakeNext()
{
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    if (!pEntry)
        return Handle_14007A460();
    Handle_14007A460 tNext(static_cast<Handle_14007A460&&>(pEntry->tNext));
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tNext));
}
__forceinline Handle_14007A460& Handle_14007A460::Append(Handle_14007A460&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_14007A460&&>(tNew);
        return *this;
    }
    Entry_14007A5A0* pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_14007A5A0*)sub_000000014007A5A0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
extern void* g_000000014162D4B0[];   // 0x000000014162D4B0

struct IAction_14065E540
{
    virtual void Destroy(int nFlags);
    virtual void Run();
};
// An action held in place or, with the low bit set, on the heap.
struct Action_14065E540
{
    unsigned long long nValue;              // 0x00
    unsigned char aStorage[0x20];           // 0x08

    __forceinline explicit Action_14065E540(void** pVtbl) { *(void***)this = pVtbl; }
    __forceinline Action_14065E540(Action_14065E540&& tOther) : nValue(1) { sub_000000014007FF80(&nValue, &tOther.nValue); }
    __forceinline ~Action_14065E540()
    {
        if (IAction_14065E540* pAction = Get())
        {
            pAction->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
    __forceinline IAction_14065E540* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IAction_14065E540*)(nValue & ~1ull) : (IAction_14065E540*)this;
    }
};
struct Deque_0000000140089E70;
void sub_0000000140089E70(Deque_0000000140089E70* pQueue);   // 0x0000000140089E70
struct Lock_14065E540
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_14065E540(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_14065E540() { ReleaseSRWLockExclusive(pLock); }
};
struct Queue_14065E540
{
    Action_14065E540** ppBlocks;            // 0x00
    unsigned long long nBlocks;             // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
    _RTL_SRWLOCK tLock;                     // 0x20

    __forceinline Action_14065E540 Pop()
    {
        Lock_14065E540 tScope(&tLock);
        if (!nSize)
            return Action_14065E540(g_000000014162D4B0);
        Action_14065E540 tAction(static_cast<Action_14065E540&&>(ppBlocks[(nOffset >> 3) & (nBlocks - 1)][nOffset & 7]));
        sub_0000000140089E70(reinterpret_cast<Deque_0000000140089E70*>(this));
        return Action_14065E540(static_cast<Action_14065E540&&>(tAction));
    }
};
struct Worker_140089D50
{
    char unk0x00[0x50];
    Queue_14065E540 tQueue;                 // 0x50
};
Worker_140089D50* sub_0000000140089D50();   // 0x0000000140089D50
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140B8C980(Registry_140B8B7B0* pRegistry);   // 0x0000000140B8C980

void sub_000000014152B1B0();   // 0x000000014152B1B0
struct Holder1400613E0
{
    void* pValue;
};
extern Holder1400613E0 g_0000000141F784F0;   // 0x0000000141F784F0
struct Initializer1400613E0
{
    Initializer1400613E0()
    {
        g_0000000141F784F0.pValue = 0;
        atexit(sub_000000014152B1B0);
    }
};
__forceinline void InitHolder_1400613E0() { static Initializer1400613E0 s_Init; }

struct Widget
{
    char aPad[0x51];
    bool visible;                           // 0x51
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
void sub_0000000140586870();   // 0x0000000140586870
void sub_00000001405E4FD0();   // 0x00000001405E4FD0
// iblis: differs the callee reads no argument and this caller sets none
extern unsigned long long g_0000000141C817B8;   // 0x0000000141C817B8
// iblis: differs the same object, under the type this unit uses
int sub_00000001404B4670();   // 0x00000001404B4670
void sub_00000001404B92E0();   // 0x00000001404B92E0
void sub_00000001404B4520();   // 0x00000001404B4520
void sub_00000001405E5400();   // 0x00000001405E5400
void sub_000000014009ECD0();   // 0x000000014009ECD0
void sub_0000000140134E20();   // 0x0000000140134E20
void sub_00000001404B4F60();   // 0x00000001404B4F60
struct Manager_140C088E0
{
    char pad00[0x46B8];
    char t46B8[1];                          // 0x46B8
};
Manager_140C088E0* sub_0000000140C088E0();   // 0x0000000140C088E0
// iblis: differs the same parameters, under the types this unit uses
void sub_0000000140C0A3F0(void* pThis);   // 0x0000000140C0A3F0
void sub_000000014075C620(float fScale);   // 0x000000014075C620
extern float g_0000000141735940;   // 0x0000000141735940
extern bool g_0000000141E076DA;   // 0x0000000141E076DA
extern bool g_0000000141E076DB;   // 0x0000000141E076DB
extern void* g_0000000141E07BC0;   // 0x0000000141E07BC0

struct Step_14065E540
{
    Action_14065E540 tFrame;                // 0x00

    Handle_14007A460 sub_000000014065E540(Handle_14007A460 tIn);
};

// 0x000000014065E540
Handle_14007A460 Step_14065E540::sub_000000014065E540(Handle_14007A460 tIn)
{
    if (g_0000000141E076DB)
        return tIn.TakeNext();
    if (g_0000000141E076DA && g_0000000141E07BC0)
        ((void (*)())g_0000000141E07BC0)();
    sub_000000014075C620(g_0000000141735940);
    tFrame.Get()->Run();
    sub_0000000140B8C980(sub_0000000140B8B7B0());
    {
        Action_14065E540 tAction(sub_0000000140089D50()->tQueue.Pop());
        tAction.Get()->Run();
    }
    InitHolder_1400613E0();
    sub_00000001405E4FD0();
    if (!g_0000000141C817B8 && sub_00000001404B4670())
    {
        sub_00000001404B92E0();
        sub_00000001404B4520();
        sub_00000001405E5400();
        sub_000000014009ECD0();
        sub_0000000140134E20();
        sub_00000001404B4F60();
        sub_0000000140C088E0();
        sub_0000000140C0A3F0(sub_0000000140C088E0()->t46B8);
    }
    Widget* pLogo;
    if (!g_0000000141E076A8 || !(pLogo = sub_0000000140620140(g_0000000141E076A8, "LogoMenuPanel")) || !pLogo->visible)
        sub_0000000140586870();
    return Handle_14007A460(static_cast<Handle_14007A460&&>(tIn));
}
