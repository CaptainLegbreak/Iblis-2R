#include <intrin.h>
class RefCount_1400666A0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;                    // 0x08
    long volatile nWeaks;                   // 0x0C
};
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
void sub_0000000140B4DDE0(void* pList, char* pObject);   // 0x0000000140B4DDE0
struct State_14074B390 { long volatile nState; };
struct Weak_14074B390;
struct Shared_14074B390
{
    State_14074B390* pObject;                // 0x00
    RefCount_1400666A0* pRefCount;          // 0x08

    ~Shared_14074B390()
    {
        RefCount_1400666A0* p = pRefCount;
        if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1)
        {
            p->Destroy();
            const long nWeaks = _InterlockedExchangeAdd(&p->nWeaks, -1);
            if (nWeaks - 1 == 0)
                p->DeleteThis();
        }
    }
};
struct Loader_14074B390;
struct Source_14074B390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual Loader_14074B390* GetLoader();   // +0x50
};
struct Loader_14074B390
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Free(Source_14074B390* pSource);   // +0x10
};
struct Request_14074B390
{
    State_14074B390* pState;                 // 0x00
    RefCount_1400666A0* pRefCount;          // 0x08
    Source_14074B390* pSource;               // 0x10
};
struct Registry_140749CE0
{
    char pad000[0xC8];
    char aRequests[0x98];                   // 0x0C8
    _RTL_SRWLOCK tLock;                     // 0x160
};
Registry_140749CE0* sub_0000000140749CE0();   // 0x0000000140749CE0
void sub_000000014074B5D0(Shared_14074B390* pState);   // 0x000000014074B5D0

inline bool AddUse_14074B390(RefCount_1400666A0* p)
{
    for (long n = p->nUses; n != 0;)
    {
        const long nOld = _InterlockedCompareExchange(&p->nUses, n + 1, n);
        if (nOld == n)
            return true;
        n = nOld;
    }
    return false;
}

inline void Release1(RefCount_1400666A0* p) { if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1) { p->Destroy(); if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); } }
inline void Release2(RefCount_1400666A0* p) { if (!p) return; if (_InterlockedExchangeAdd(&p->nUses, -1) == 1) { p->Destroy(); if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); } }
inline void Release3(Request_14074B390* q) { RefCount_1400666A0* p = q->pRefCount; if (p && _InterlockedExchangeAdd(&p->nUses, -1) == 1) { p->Destroy(); if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); } }
inline void Release4(Request_14074B390* q) { if (q->pRefCount) { RefCount_1400666A0* p = q->pRefCount; if (_InterlockedExchangeAdd(&p->nUses, -1) == 1) { p->Destroy(); if (_InterlockedExchangeAdd(&p->nWeaks, -1) == 1) p->DeleteThis(); } } }
inline void Lock1(Shared_14074B390* t, const Request_14074B390* q) { t->pObject = q->pState; t->pRefCount = q->pRefCount; if (t->pRefCount && !AddUse_14074B390(t->pRefCount)) t->pObject = nullptr; }
inline void Lock2(Shared_14074B390* t, const Request_14074B390* q) { RefCount_1400666A0* p = q->pRefCount; t->pObject = q->pState; t->pRefCount = p; if (p && !AddUse_14074B390(p)) t->pObject = nullptr; }
inline void Lock3(Shared_14074B390* t, const Request_14074B390* q) { t->pObject = q->pState; t->pRefCount = q->pRefCount; if (t->pRefCount) { if (!AddUse_14074B390(t->pRefCount)) t->pObject = nullptr; } }
inline void Finish(State_14074B390* p, int nResult) { int n; if (nResult == 1) n = 3; else n = 4; _InterlockedExchange(&p->nState, n); }
inline void Finish2(State_14074B390* p, bool bOk) { _InterlockedExchange(&p->nState, bOk ? 3 : 4); }
inline void Free(Source_14074B390* p) { p->GetLoader()->Free(p); }
// Called when a request is done: frees its source and itself, keeps the result in its state and tells who waits.
// 0x000000014074B390
void sub_000000014074B390(int nResult, Request_14074B390* pRequest)
{
    Registry_140749CE0* pRegistry = sub_0000000140749CE0();
    Free(pRequest->pSource);
    Shared_14074B390 tState; Lock2(&tState, pRequest);
    Release1(pRequest->pRefCount);
    AcquireSRWLockExclusive(&pRegistry->tLock);
    sub_0000000140B4DDE0(pRegistry->aRequests, reinterpret_cast<char*>(pRequest));
    ReleaseSRWLockExclusive(&pRegistry->tLock);
    _InterlockedExchange(&tState.pObject->nState, nResult == 1 ? 3 : 4);
    sub_000000014074B5D0(&tState);
}
