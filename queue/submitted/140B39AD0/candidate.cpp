#include <atomic>
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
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
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct OpId_140B39AD0
{
    unsigned long long n;
};

struct Tact_140B39AD0;
struct Op_140B39AD0;
struct RefCounted_140B37A70;
void sub_0000000140B37A70(RefCounted_140B37A70* pObject);   // 0x0000000140B37A70

struct Queue_140B39AD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfTask)(RefCounted_140B37A70*), Op_140B39AD0* pOp);   // 0x10
};

// A reference-counted async operation.
struct Op_140B39AD0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140B39AD0* pTact;                          // 0x10
    OpId_140B39AD0 nId;                             // 0x18
    void (*pfDone)(void* pContext, Tact_140B39AD0* pTact, OpId_140B39AD0 nId);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    bool bPending;                          // 0x31
    bool bCancelled;                        // 0x32
    char pad_0033[5];
    char tWaiters[0x18];                    // 0x38
    unsigned char nState;                   // 0x50
    char pad_0051[7];
    unsigned char aKey[0x10];               // 0x58
    char pad_0068[4];
    unsigned char aEncodedKey[0x10];        // 0x6C
    char pad_007C[0xAC];
    int nStreams;                           // 0x128
    char pad_012C[0x8C];
    std::atomic<int> nWaiting;             // 0x1B8
    char pad_01BC[0x5C];
    unsigned char nError;                   // 0x218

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

struct OpRef_140B39AD0
{
    Op_140B39AD0* p;

    OpRef_140B39AD0(Op_140B39AD0* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140B39AD0()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140B2C8B0;
ThreadLock_140B2C8B0* sub_0000000140B2C8B0(ThreadLock_140B2C8B0* pLock);   // 0x0000000140B2C8B0

struct Tact_140B39AD0
{
    void* p0000;
    char tOps[0x9F8];                       // 0x08
    Queue_140B39AD0* pQueue;                        // 0xA00
};

inline void Op_140B39AD0::Continue(unsigned char nNext)
{
    nState = nNext;
    pTact->pQueue->Post(&sub_0000000140B37A70, this);
}

struct Tracker_140B39AD0;
unsigned char sub_0000000140B33FE0(Tracker_140B39AD0* pOps, OpId_140B39AD0 nId);   // 0x0000000140B33FE0
// iblis: differs returns the operation's error, which this caller uses; the others drop it

// Gets the result of an async operation.
inline unsigned char GetResult_140B39AD0(Tact_140B39AD0* pTact, OpId_140B39AD0 nId)
{
    if (!pTact)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        return 3;
    }
    return sub_0000000140B33FE0((Tracker_140B39AD0*)pTact->tOps, nId);
}

// One of the downloads of a read.
struct Stream_140B39AD0
{
    Op_140B39AD0* pOp;                              // 0x00
    char pad_0008[0x28];
    bool bIgnored;                          // 0x30
};
void sub_0000000140B39CB0(Op_140B39AD0* pOp, Stream_140B39AD0* pStream);   // 0x0000000140B39CB0

// Takes the result of one of the downloads of a read; the last one lets the read go on.
// 0x0000000140B39AD0
void sub_0000000140B39AD0(Stream_140B39AD0* pStream, Tact_140B39AD0* pTact, OpId_140B39AD0 nId)
{
    unsigned char nError = GetResult_140B39AD0(pTact, nId);
    Op_140B39AD0* const pOp = pStream->pOp;
    void** pLock = (void**)sub_0000000140B2C8B0((ThreadLock_140B2C8B0*)pOp->tWaiters);
    OpRef_140B39AD0 tKeep(pOp);
    if (!pStream->bIgnored)
    {
        if (nError != 0 && nError != 2)
        {
            char szEncodedKey[0x21];
            char szKey[0x21];
            sub_0000000140BC60B0(szKey, sizeof(szKey), pOp->aKey, 16);
            sub_0000000140BC60B0(szEncodedKey, sizeof(szEncodedKey), pOp->aEncodedKey, 16);
            sub_0000000140BD1C10("tact", 4, "<>", 0, "Streamer failed for '%s|%s'. Error (%u): %s", szKey, szEncodedKey, (unsigned int)nError, g_0000000141D1C640[nError]);
            if (nError == 3)
                nError = 1;
        }
        if (nError == 10 || nError == 11 || pOp->nError == 0)
            pOp->nError = nError;
    }
    --pOp->nStreams;
    sub_0000000140B39CB0(pOp, pStream);
    if (pOp->nStreams == 0 && pOp->nWaiting.load() == 0)
        pOp->Continue(0xF);
    if (pLock)
        *pLock = nullptr;
}
