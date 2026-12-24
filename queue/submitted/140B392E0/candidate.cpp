#include <intrin.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct OpId { unsigned long long n; };
struct Tact_140B392E0;

// A reference-counted async operation.
struct Op_140B392E0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140B392E0* pTact;                          // 0x10
    OpId nId;                 // 0x18
    void (*pfDone)(void* pContext, Tact_140B392E0* pTact, OpId nId);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    bool bPending;                          // 0x31
    char pad_0032[6];
    char tWaiters[0x18];                    // 0x38
    unsigned char nState;                   // 0x50
    char pad_0051[0x1B];
    unsigned char aKey[0x10];               // 0x6C
    char pad_007C[0x1C];
    char* pDest;                            // 0x98
    bool bPartial;                          // 0xA0
    char pad_00A1[0x2F];
    char* pBuffer;                          // 0xD0
    char pad_00D8[0x120];
    void* pStreamer;                        // 0x1F8

    unsigned char TakeResult(OpId nId);
    void OnDownloaded(OpId nId);
    void Continue(unsigned char nNext);
    void Finish(unsigned char nError)
    {
        nState = 0x10;
        nResult = nError;
        bPending = false;
        if (pfDone)
            pfDone(pContext, pTact, nId);
    }
};

struct OpRef_140B392E0
{
    Op_140B392E0* p;

    OpRef_140B392E0(Op_140B392E0* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140B392E0()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0
namespace Known_140BC60B0
{
extern const char g_00000001416A9258[];   // 0x00000001416A9258

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140BC60B0
static __declspec(noinline) long long sub_0000000140BC60B0(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
{
    unsigned long long nNeeded = nSize * 2;
    if (szOut && nCapacity)
    {
        char* pOut = szOut;
        char* const pEnd = szOut + nCapacity - 1;
        long long i = 0;
        while (pOut < pEnd)
        {
            if (i >= nSize || pEnd - pOut < 2)
                break;
            *pOut++ = g_00000001416A9258[pSource[i] >> 4];
            *pOut++ = g_00000001416A9258[pSource[i] & 0xF];
            ++i;
        }
        if (pOut != szOut + nNeeded)
            *szOut = 0;
        else
            *pOut = 0;
    }
    return nNeeded;
}
}
using Known_140BC60B0::sub_0000000140BC60B0;
void sub_0000000140B37A70(Op_140B392E0* pObject);   // 0x0000000140B37A70
// iblis: differs this unit's own types for the same values

struct Tracker_140B392E0;
unsigned char sub_0000000140B33FE0(Tracker_140B392E0* pOps, OpId nId);   // 0x0000000140B33FE0
// iblis: differs this unit's own types for the same values

struct Queue_140B392E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfTask)(Op_140B392E0*), Op_140B392E0* pOp);   // 0x10
};

struct Tact_140B392E0
{
    void* p0000;
    char tOps[0x9F8];                       // 0x08
    Queue_140B392E0* pQueue;                        // 0xA00
};

// Gets the result of an async operation.
inline unsigned char GetResult_140B392E0(Tact_140B392E0* pTact, OpId nId)
{
    if (!pTact)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        return 3;
    }
    return sub_0000000140B33FE0((Tracker_140B392E0*)pTact->tOps, nId);
}

inline unsigned char Op_140B392E0::TakeResult(OpId nId)
{
    pStreamer = nullptr;
    return GetResult_140B392E0(pTact, nId);
}
inline void Op_140B392E0::Continue(unsigned char nNext)
{
    nState = nNext;
    pTact->pQueue->Post(&sub_0000000140B37A70, this);
}

inline void Op_140B392E0::OnDownloaded(OpId nId)
{
    if (TakeResult(nId) != 0)
    {
        char szKey[0x21];
        sub_0000000140BC60B0(szKey, sizeof(szKey), aKey, sizeof(aKey));
        Continue(9);
        return;
    }
    if (pDest != pBuffer)
    {
        Continue(0xF);
        return;
    }
    Finish(bPartial ? 0xE : 0);
}
// Takes the result of the download behind a read.
// 0x0000000140B392E0
void sub_0000000140B392E0(Op_140B392E0* pOp, void* pUnused, OpId nId)
{
    void** pLock = (void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pOp->tWaiters);
    OpRef_140B392E0 tKeep(pOp);
    [&]() -> void
    {
        pOp->OnDownloaded(nId);
        if (pLock)
            *pLock = nullptr;
    }();
}
