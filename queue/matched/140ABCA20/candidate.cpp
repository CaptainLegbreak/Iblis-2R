#include <intrin.h>

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Tact_140ABCA20;

// A reference-counted async operation.
struct Op_140ABCA20
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140ABCA20* pTact;                          // 0x10
    unsigned long long nId;                 // 0x18
    void (*pfDone)(void* pContext, Tact_140ABCA20* pTact, unsigned long long nId);   // 0x20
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

// The link knew that 0x140AB4050 keeps no pointer to its result: without noalias the operation is read again.
// An operation with a reference and its lock held.
struct LockedOp_140ABCA20
{
    Op_140ABCA20* pOp;
    void** pLock;

    ~LockedOp_140ABCA20()
    {
        Op_140ABCA20* const p = pOp;
        if (pLock)
            *pLock = nullptr;
        if (p && _InterlockedExchangeAdd(&p->nRefs, -1) == 1)
            pOp->Destroy();
    }
    Op_140ABCA20* operator->() const { return pOp; }
};

struct Key_140ABCA20
{
    unsigned char aBytes[16];               // 0x00
    unsigned int nSize;                     // 0x10
};

// What a read of a file needs to know about it.
struct FileInfo_140ABCA20
{
    Key_140ABCA20 tContentKey;                      // 0x00
    Key_140ABCA20 tEncodedKey;                      // 0x14
    const char* szEncoding;                 // 0x28
    unsigned char nKind;                    // 0x30
    bool bFlag;                             // 0x31
    void* pExtra;                           // 0x38
};

struct Tracker_140ABCA20
{
    __declspec(noalias) LockedOp_140ABCA20 sub_0000000140AB4050(void (*pfDone)(void*, Tact_140ABCA20*, unsigned long long), void* pContext);   // 0x0000000140AB4050
};
unsigned char sub_0000000140ABA020(Tracker_140ABCA20* pOps, unsigned long long nId);   // 0x0000000140ABA020
// iblis: differs its result is used here, and its arguments have their types
void sub_0000000140ABD2F0(Op_140ABCA20* pOp, const FileInfo_140ABCA20* pInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned char nMode, unsigned int nFlags, bool bFlag, void* pExtra);   // 0x0000000140ABD2F0

struct Tact_140ABCA20
{
    void* p0000;
    Tracker_140ABCA20 tOps;                         // 0x08
};

struct PatchManifest_140ABCA20
{
    Tact_140ABCA20* pTact;                          // 0x00
    Key_140ABCA20 tKey;                             // 0x08
};

inline unsigned long long StartRead_140ABCA20(Tact_140ABCA20* pTact, const FileInfo_140ABCA20& tInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize)
{
    const LockedOp_140ABCA20 tOp = pTact->tOps.sub_0000000140AB4050(nullptr, nullptr);
    Op_140ABCA20* const pOp = tOp.pOp;
    pOp->bSynchronous = true;
    sub_0000000140ABD2F0(pOp, &tInfo, pBuffer, nOffset, nSize, 3, 2, false, nullptr);
    return pOp->nId;
}

// Reads a span of the patch manifest and waits for it.
// 0x0000000140ABCA20
unsigned char sub_0000000140ABCA20(PatchManifest_140ABCA20* pThis, void* pBuffer, unsigned int nOffset, unsigned int nSize)
{
    FileInfo_140ABCA20 tInfo;
    tInfo.tContentKey = pThis->tKey;
    tInfo.tEncodedKey = pThis->tKey;
    tInfo.szEncoding = "n";
    tInfo.nKind = 0x10;
    tInfo.bFlag = false;
    tInfo.pExtra = nullptr;
    const unsigned long long nId = StartRead_140ABCA20(pThis->pTact, tInfo, pBuffer, nOffset, nSize);
    return sub_0000000140ABA020(&pThis->pTact->tOps, nId);
}
