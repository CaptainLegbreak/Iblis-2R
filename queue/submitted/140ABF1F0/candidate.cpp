extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)
struct OpId_140ABF1F0
{
    unsigned long long n;
};

struct Tact_140ABF1F0;
struct Element_140AB7FF0
{
    void* p;
};
struct Array_140AB7FF0
{
    void* pAllocator;                       // 0x00
    Element_140AB7FF0* pData;               // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    void Add(const Element_140AB7FF0& t);
};
void sub_0000000140AB7FF0(Array_140AB7FF0* pArray, unsigned int nMinCapacity);   // 0x0000000140AB7FF0
inline void Array_140AB7FF0::Add(const Element_140AB7FF0& t)
{
    if (nSize == nCapacity)
        sub_0000000140AB7FF0(this, nSize + 1);
    pData[nSize] = t;
    ++nSize;
}
struct Op_140ABFB10;
struct RefCounted_140ABDAB0;
void sub_0000000140ABDAB0(RefCounted_140ABDAB0* pObject);   // 0x0000000140ABDAB0

struct Queue_140ABF1F0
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
    Tact_140ABF1F0* pTact;                          // 0x10
    OpId_140ABF1F0 nId;                             // 0x18
    void (*pfDone)(void* pContext, Tact_140ABF1F0* pTact, OpId_140ABF1F0 nId);   // 0x20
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
    char pad_007C[0x1C];
    char* pDest;                            // 0x98
    bool bPartial;                          // 0xA0
    char pad_00A1[0x2F];
    char* pBuffer;                          // 0xD0
    char pad_00D8[0xE0];
    unsigned int nWaiting;                  // 0x1B8
    char pad_01BC[0x24];
    Array_140AB7FF0 tMissing;               // 0x1E0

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

struct OpRef_140ABF1F0
{
    Op_140ABFB10* p;

    OpRef_140ABF1F0(Op_140ABFB10* pOp) : p(pOp)
    {
        if (p)
            _InterlockedExchangeAdd(&p->nRefs, 1);
    }
    ~OpRef_140ABF1F0()
    {
        if (_InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            p->Destroy();
    }
};

struct ThreadLock_140AB2810;
ThreadLock_140AB2810* sub_0000000140AB2810(ThreadLock_140AB2810* pLock);   // 0x0000000140AB2810

struct Tact_140ABF1F0
{
    void* p0000;
    char tOps[0x9F8];                       // 0x08
    Queue_140ABF1F0* pQueue;                        // 0xA00
};

inline void Op_140ABFB10::Continue(unsigned char nNext)
{
    nState = nNext;
    pTact->pQueue->Post(&sub_0000000140ABDAB0, this);
}

// One of the blocks of a read.
struct Block_140ABF1F0
{
    Op_140ABFB10* pOp;                      // 0x00
    void* p0008;                            // 0x08
};
struct Stream_140ABFB10;
void sub_0000000140ABFCF0(Op_140ABFB10* pOp, Stream_140ABFB10* pStream);   // 0x0000000140ABFCF0

// Takes the result of looking up one of the blocks of a read; the last one lets the read go on.
// 0x0000000140ABF1F0
void sub_0000000140ABF1F0(Block_140ABF1F0* pBlock, bool bMissing)
{
    Op_140ABFB10* const pOp = pBlock->pOp;
    void** pLock = (void**)sub_0000000140AB2810((ThreadLock_140AB2810*)pOp->tWaiters);
    OpRef_140ABF1F0 tKeep(pOp);
    if (bMissing)
        pOp->tMissing.Add(*(Element_140AB7FF0*)&pBlock->p0008);
    sub_0000000140ABFCF0(pOp, (Stream_140ABFB10*)pBlock);
    if (pOp->nWaiting <= 0)
    {
        if (pOp->tMissing.nSize == pOp->nWaiting)   // no lookup waits: none of the blocks is missing either
        {
            if (pOp->pBuffer != pOp->pDest)
                pOp->Continue(0xF);
            else
                pOp->Finish(pOp->bPartial ? 0xE : 0);
        }
        else
            pOp->Continue(9);
    }
    if (pLock)
        *pLock = nullptr;
}
