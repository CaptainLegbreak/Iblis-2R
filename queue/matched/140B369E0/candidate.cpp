#include <intrin.h>

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Tact_140B369E0;

// A reference-counted async operation.
struct Op_140B369E0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140B369E0* pTact;                          // 0x10
    unsigned long long nId;                 // 0x18
    void (*pfDone)(void* pContext, Tact_140B369E0* pTact, unsigned long long nId);   // 0x20
    void* pContext;                         // 0x28
    unsigned char nResult;                  // 0x30
    bool bPending;                          // 0x31
    char pad_0032[6];
    char tWaiters[0x18];                    // 0x38
    unsigned char nState;                   // 0x50
    char pad_0051[0x6C];
    bool bSynchronous;                      // 0xBD

    void Finish(unsigned char nError)
    {
        nState = 0x10;
        nResult = nError;
        bPending = false;
        if (pfDone)
            pfDone(pContext, pTact, nId);
    }
};

// The link knew that 0x140B2E030 keeps no pointer to its result: without noalias the operation is read again.
// An operation with a reference and its lock held.
struct LockedOp_140B369E0
{
    Op_140B369E0* pOp;
    void** pLock;

    ~LockedOp_140B369E0()
    {
        Op_140B369E0* const p = pOp;
        if (pLock)
            *pLock = nullptr;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            pOp->Destroy();
    }
    Op_140B369E0* operator->() const { return pOp; }
};

struct Key_140B369E0
{
    unsigned char aBytes[16];               // 0x00
    unsigned int nSize;                     // 0x10
};

// What a read of a file needs to know about it.
struct FileInfo_140B369E0
{
    Key_140B369E0 tContentKey;                      // 0x00
    Key_140B369E0 tEncodedKey;                      // 0x14
    const char* szEncoding;                 // 0x28
    unsigned char nKind;                    // 0x30
    bool bFlag;                             // 0x31
    void* pExtra;                           // 0x38
};

struct Tracker_140B369E0
{
    __declspec(noalias) LockedOp_140B369E0 sub_0000000140B2E030(void (*pfDone)(void*, Tact_140B369E0*, unsigned long long), void* pContext);   // 0x0000000140B2E030
};
unsigned char sub_0000000140B33FE0(Tracker_140B369E0* pOps, unsigned long long nId);   // 0x0000000140B33FE0
// iblis: differs its result is used here, and its arguments have their types
void sub_0000000140B372B0(Op_140B369E0* pOp, const FileInfo_140B369E0* pInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned char nMode, unsigned int nFlags, bool bFlag, void* pExtra);   // 0x0000000140B372B0

struct Tact_140B369E0
{
    void* p0000;
    Tracker_140B369E0 tOps;                         // 0x08
};

struct PatchManifest_140B369E0
{
    Tact_140B369E0* pTact;                          // 0x00
    Key_140B369E0 tKey;                             // 0x08
};

inline unsigned long long StartRead_140B369E0(Tact_140B369E0* pTact, const FileInfo_140B369E0& tInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize)
{
    const LockedOp_140B369E0 tOp = pTact->tOps.sub_0000000140B2E030(nullptr, nullptr);
    Op_140B369E0* const pOp = tOp.pOp;
    pOp->bSynchronous = true;
    sub_0000000140B372B0(pOp, &tInfo, pBuffer, nOffset, nSize, 3, 2, false, nullptr);
    return pOp->nId;
}

// Reads a span of the patch manifest and waits for it.
// 0x0000000140B369E0
unsigned char sub_0000000140B369E0(PatchManifest_140B369E0* pThis, void* pBuffer, unsigned int nOffset, unsigned int nSize)
{
    FileInfo_140B369E0 tInfo;
    tInfo.tContentKey = pThis->tKey;
    tInfo.tEncodedKey = pThis->tKey;
    tInfo.szEncoding = "n";
    tInfo.nKind = 0x10;
    tInfo.bFlag = false;
    tInfo.pExtra = nullptr;
    const unsigned long long nId = StartRead_140B369E0(pThis->pTact, tInfo, pBuffer, nOffset, nSize);
    return sub_0000000140B33FE0(&pThis->pTact->tOps, nId);
}
