#include <atomic>
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
namespace Known_140B4BD10
{
extern const char g_00000001415C32E8[];   // 0x00000001415C32E8

// Writes bytes as lower-case hex text (an empty text when they do not fit) and returns the length that all of them need.
// 0x0000000140B4BD10
static __declspec(noinline) long long sub_0000000140B4BD10(char* szOut, unsigned long long nCapacity, const unsigned char* pSource, unsigned long long nSize)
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
            *pOut++ = g_00000001415C32E8[pSource[i] >> 4];
            *pOut++ = g_00000001415C32E8[pSource[i] & 0xF];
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
using Known_140B4BD10::sub_0000000140B4BD10;
extern const char* g_0000000141C2D480[];   // 0x0000000141C2D480
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct OpId_140ABFB10
{
    unsigned long long n;
};

struct Tact_140ABFB10;
struct Op_140ABFB10;
struct RefCounted_140ABDAB0;
void sub_0000000140ABDAB0(RefCounted_140ABDAB0* pObject);   // 0x0000000140ABDAB0

struct Queue_140ABFB10
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Post(void (*pfTask)(RefCounted_140ABDAB0*), Op_140ABFB10* pOp);   // 0x10
};

// A reference-counted async operation.
struct Op_140ABFB10
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140ABFB10* pTact;                          // 0x10
    OpId_140ABFB10 nId;                             // 0x18
    void (*pfDone)(void* pContext, Tact_140ABFB10* pTact, OpId_140ABFB10 nId);   // 0x20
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

struct OpRef_140ABFB10
{
    Op_140ABFB10* p;

    OpRef_140ABFB10(Op_140ABFB10* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140ABFB10()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810

struct Tact_140ABFB10
{
    void* p0000;
    char tOps[0x9F8];                       // 0x08
    Queue_140ABFB10* pQueue;                        // 0xA00
};

inline void Op_140ABFB10::Continue(unsigned char nNext)
{
    nState = nNext;
    pTact->pQueue->Post(&sub_0000000140ABDAB0, this);
}

struct Tracker_140ABFB10;
unsigned char sub_0000000140ABA020(Tracker_140ABFB10* pOps, OpId_140ABFB10 nId);   // 0x0000000140ABA020
// iblis: differs returns the operation's error, which this caller uses; the others drop it

// Gets the result of an async operation.
inline unsigned char GetResult_140ABFB10(Tact_140ABFB10* pTact, OpId_140ABFB10 nId)
{
    if (!pTact)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to get the result of async op. Invalid tact instance.");
        return 3;
    }
    return sub_0000000140ABA020((Tracker_140ABFB10*)pTact->tOps, nId);
}

// One of the downloads of a read.
struct Stream_140ABFB10
{
    Op_140ABFB10* pOp;                              // 0x00
    char pad_0008[0x28];
    bool bIgnored;                          // 0x30
};
void sub_0000000140ABFCF0(Op_140ABFB10* pOp, Stream_140ABFB10* pStream);   // 0x0000000140ABFCF0

// Takes the result of one of the downloads of a read; the last one lets the read go on.
// 0x0000000140ABFB10
void sub_0000000140ABFB10(Stream_140ABFB10* pStream, Tact_140ABFB10* pTact, OpId_140ABFB10 nId)
{
    unsigned char nError = GetResult_140ABFB10(pTact, nId);
    Op_140ABFB10* const pOp = pStream->pOp;
    void** pLock = (void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pOp->tWaiters);
    OpRef_140ABFB10 tKeep(pOp);
    if (!pStream->bIgnored)
    {
        if (nError != 0 && nError != 2)
        {
            char szEncodedKey[0x21];
            char szKey[0x21];
            sub_0000000140B4BD10(szKey, sizeof(szKey), pOp->aKey, 16);
            sub_0000000140B4BD10(szEncodedKey, sizeof(szEncodedKey), pOp->aEncodedKey, 16);
            sub_0000000140B57020("tact", 4, "<>", 0, "Streamer failed for '%s|%s'. Error (%u): %s", szKey, szEncodedKey, (unsigned int)nError, g_0000000141C2D480[nError]);
            if (nError == 3)
                nError = 1;
        }
        if (nError == 10 || nError == 11 || pOp->nError == 0)
            pOp->nError = nError;
    }
    --pOp->nStreams;
    sub_0000000140ABFCF0(pOp, pStream);
    if (pOp->nStreams == 0 && pOp->nWaiting.load() == 0)
        pOp->Continue(0xF);
    if (pLock)
        *pLock = nullptr;
}
