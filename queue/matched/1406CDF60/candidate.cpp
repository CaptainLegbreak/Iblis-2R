// iblis: std:c++17
extern "C" int __cdecl atexit(void (__cdecl* pfnFunction)(void));
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Step_1400893F0;
void* sub_00000001400893F0(unsigned int nKey);   // 0x00000001400893F0
void sub_00000001400892B0(int nId);   // 0x00000001400892B0

// A step that waits, by its id; it owns the callback under that id.
struct Handle_1400892B0
{
    int nId;                                // 0x00

    __forceinline Handle_1400892B0() : nId(0) {}
    __forceinline explicit Handle_1400892B0(int n) : nId(n) {}
    __forceinline int Detach() { const int nOld = nId; nId = 0; return nOld; }
    __forceinline Handle_1400892B0(Handle_1400892B0&& tOther) : nId(tOther.Detach()) {}
    __forceinline ~Handle_1400892B0() { Reset(); }
    __forceinline void Reset()
    {
        const int nOld = nId;
        nId = 0;
        sub_00000001400892B0(nOld);
    }
    __forceinline Handle_1400892B0& operator=(Handle_1400892B0&& tOther)
    {
        const int nNew = tOther.nId;
        tOther.nId = 0;
        Reset();
        nId = nNew;
        return *this;
    }
    __forceinline Handle_1400892B0 TakeNext();
    __forceinline Handle_1400892B0& Append(Handle_1400892B0&& tNext);
};
// What is stored under an id: the callback and the step after it.
struct Entry_1400893F0
{
    char aCallback[0x28];                   // 0x00
    Handle_1400892B0 tNext;                 // 0x28
};
__forceinline Handle_1400892B0 Handle_1400892B0::TakeNext()
{
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    if (!pEntry)
        return Handle_1400892B0();
    Handle_1400892B0 tNext(static_cast<Handle_1400892B0&&>(pEntry->tNext));
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tNext));
}
__forceinline Handle_1400892B0& Handle_1400892B0::Append(Handle_1400892B0&& tNew)
{
    if (!nId)
    {
        *this = static_cast<Handle_1400892B0&&>(tNew);
        return *this;
    }
    Entry_1400893F0* pEntry = (Entry_1400893F0*)sub_00000001400893F0(nId);
    while (pEntry->tNext.nId)
        pEntry = (Entry_1400893F0*)sub_00000001400893F0(pEntry->tNext.nId);
    pEntry->tNext.nId = tNew.nId;
    tNew.nId = 0;
    return *this;
}


union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
extern void* g_00000001417193F0[];   // 0x00000001417193F0

struct IAction_1406CDF60
{
    virtual void Destroy(int nFlags);
    virtual void Run();
};
// An action held in place or, with the low bit set, on the heap.
struct Action_1406CDF60
{
    unsigned long long nValue;              // 0x00
    unsigned char aStorage[0x20];           // 0x08

    __forceinline explicit Action_1406CDF60(void** pVtbl) { *(void***)this = pVtbl; }
    __forceinline Action_1406CDF60(Action_1406CDF60&& tOther) : nValue(1) { sub_000000014008F8C0(&nValue, &tOther.nValue); }
    __forceinline ~Action_1406CDF60()
    {
        if (IAction_1406CDF60* pAction = Get())
        {
            pAction->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
    __forceinline IAction_1406CDF60* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IAction_1406CDF60*)(nValue & ~1ull) : (IAction_1406CDF60*)this;
    }
};
struct Deque_000000014009A570;
void sub_000000014009A570(Deque_000000014009A570* pQueue);   // 0x000000014009A570
struct Lock_1406CDF60
{
    _RTL_SRWLOCK* pLock;
    __forceinline Lock_1406CDF60(_RTL_SRWLOCK* p) : pLock(p) { AcquireSRWLockExclusive(pLock); }
    __forceinline ~Lock_1406CDF60() { ReleaseSRWLockExclusive(pLock); }
};
struct Queue_1406CDF60
{
    Action_1406CDF60** ppBlocks;            // 0x00
    unsigned long long nBlocks;             // 0x08
    unsigned long long nOffset;             // 0x10
    unsigned long long nSize;               // 0x18
    _RTL_SRWLOCK tLock;                     // 0x20

    __forceinline Action_1406CDF60 Pop()
    {
        Lock_1406CDF60 tScope(&tLock);
        if (!nSize)
            return Action_1406CDF60(g_00000001417193F0);
        Action_1406CDF60 tAction(static_cast<Action_1406CDF60&&>(ppBlocks[(nOffset >> 3) & (nBlocks - 1)][nOffset & 7]));
        sub_000000014009A570(reinterpret_cast<Deque_000000014009A570*>(this));
        return Action_1406CDF60(static_cast<Action_1406CDF60&&>(tAction));
    }
};
struct Worker_14009A450
{
    char unk0x00[0x50];
    Queue_1406CDF60 tQueue;                 // 0x50
};
Worker_14009A450* sub_000000014009A450();   // 0x000000014009A450
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C074C0(Registry_140C062C0* pRegistry);   // 0x0000000140C074C0

void sub_00000001415B9920();   // 0x00000001415B9920
struct Holder1400662E0
{
    void* pValue;
};
extern Holder1400662E0 g_0000000142067AE0;   // 0x0000000142067AE0
struct Initializer1400662E0
{
    Initializer1400662E0()
    {
        g_0000000142067AE0.pValue = 0;
        atexit(sub_00000001415B9920);
    }
};
__forceinline void InitHolder_1400662E0() { static Initializer1400662E0 s_Init; }

struct Widget
{
    char aPad[0x51];
    bool visible;                           // 0x51
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
void sub_00000001405F56E0();   // 0x00000001405F56E0
void sub_00000001406548F0();   // 0x00000001406548F0
// iblis: differs the callee takes nothing: it writes rcx before it reads it, and its five calls leave rcx
void sub_00000001406CE1C0();   // 0x00000001406CE1C0
void sub_00000001407CD560(float fScale);   // 0x00000001407CD560
extern float g_0000000141822600;   // 0x0000000141822600
extern bool g_0000000141EF6942;   // 0x0000000141EF6942
extern bool g_0000000141EF6943;   // 0x0000000141EF6943
extern void* g_0000000141EF6E28;   // 0x0000000141EF6E28

struct Step_1406CDF60
{
    Action_1406CDF60 tFrame;                // 0x00

    Handle_1400892B0 sub_00000001406CDF60(Handle_1400892B0 tIn);
};

// 0x00000001406CDF60
Handle_1400892B0 Step_1406CDF60::sub_00000001406CDF60(Handle_1400892B0 tIn)
{
    if (g_0000000141EF6943)
        return tIn.TakeNext();
    if (g_0000000141EF6942 && g_0000000141EF6E28)
        ((void (*)())g_0000000141EF6E28)();
    sub_00000001407CD560(g_0000000141822600);
    tFrame.Get()->Run();
    sub_0000000140C074C0(sub_0000000140C062C0());
    {
        Action_1406CDF60 tAction(sub_000000014009A450()->tQueue.Pop());
        tAction.Get()->Run();
    }
    InitHolder_1400662E0();
    sub_00000001406548F0();
    sub_00000001406CE1C0();
    Widget* pLogo;
    if (!g_0000000141EF6910 || !(pLogo = sub_000000014068FC60(g_0000000141EF6910, "LogoMenuPanel")) || !pLogo->visible)
        sub_00000001405F56E0();
    return Handle_1400892B0(static_cast<Handle_1400892B0&&>(tIn));
}
