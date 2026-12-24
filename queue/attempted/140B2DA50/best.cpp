#include <intrin.h>
struct OpId { unsigned long long n; };

void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct Tact_140B2DA50;

// A reference-counted async operation.
struct Op_140B2DA50
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140B2DA50* pTact;                          // 0x10
    OpId nId;                 // 0x18
    void (*pfDone)(void* pContext, Tact_140B2DA50* pTact, OpId nId);   // 0x20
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

// An operation with a reference and its lock held.
struct LockedOp_140B2DA50
{
    Op_140B2DA50* pOp;
    void** pLock;

    ~LockedOp_140B2DA50()
    {
        if (pLock)
            *pLock = nullptr;
        if (pOp && _InterlockedExchangeAdd(&pOp->nRefs, -1) == 1)
            pOp->Destroy();
    }
    Op_140B2DA50* operator->() const { return pOp; }
};

struct Key_140B2DA50
{
    unsigned char aBytes[16];               // 0x00
    unsigned int nSize;                     // 0x10
};

// What a read of a file needs to know about it.
struct FileInfo_140B2DA50
{
    Key_140B2DA50 tContentKey;                      // 0x00
    Key_140B2DA50 tEncodedKey;                      // 0x14
    const char* szEncoding;                 // 0x28
    unsigned char nKind;                    // 0x30
    bool bFlag;                             // 0x31
    void* pExtra;                           // 0x38
};

struct Tracker_140B2DA50
{
    __declspec(noalias) LockedOp_140B2DA50 sub_0000000140B2E030(void (*pfDone)(void*, Tact_140B2DA50*, OpId), void* pContext);   // 0x0000000140B2E030
};
struct Paths_140B2DA50;
unsigned char sub_0000000140B32AE0(Paths_140B2DA50* pPaths, const char* szPath, FileInfo_140B2DA50* pInfo);   // 0x0000000140B32AE0
void sub_0000000140B372B0(Op_140B2DA50* pOp, const FileInfo_140B2DA50* pInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned char nMode, unsigned int nFlags, bool bFlag, void* pExtra);   // 0x0000000140B372B0
extern const char* g_0000000141D1C640[];   // 0x0000000141D1C640
extern const OpId g_00000001416A6EB0;   // 0x00000001416A6EB0

struct Tact_140B2DA50
{
    void* p0000;
    Tracker_140B2DA50 tOps;                         // 0x08
    char pad_0009[0x2B7];
    char tPaths[1];                         // 0x2C0
};

inline OpId Start(Tact_140B2DA50* pTact, const char* szPath, void* pBuffer, unsigned int nOffset, unsigned int nSize, void (*pfDone)(void*, Tact_140B2DA50*, OpId), void* pContext, unsigned char nMode, unsigned int nFlags)
{
    const LockedOp_140B2DA50 tOp = pTact->tOps.sub_0000000140B2E030(pfDone, pContext);
    FileInfo_140B2DA50 tInfo;
    const unsigned char nError = sub_0000000140B32AE0((Paths_140B2DA50*)tOp->pTact->tPaths, szPath, &tInfo);
    if (nError != 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to lookup file with path %s. Error(%u) : %s", szPath, (unsigned int)nError, g_0000000141D1C640[nError]);
        tOp->Finish((unsigned char)nError);
    }
    else
        sub_0000000140B372B0(tOp.pOp, &tInfo, pBuffer, nOffset, nSize, nMode, nFlags, false, nullptr);
    return tOp->nId;
}

// Starts reading a span of a file by its path; the operation's id comes back.
// 0x0000000140B2DA50
OpId sub_0000000140B2DA50(Tact_140B2DA50* pTact, const char* szPath, void* pBuffer, unsigned int nOffset, unsigned int nSize, void (*pfDone)(void*, Tact_140B2DA50*, OpId), void* pContext, unsigned char nMode, unsigned int nFlags)
{
    if (!pTact)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to start an async file span read. Invalid tact instance.");
        return g_00000001416A6EB0;
    }
    const LockedOp_140B2DA50 tOp = pTact->tOps.sub_0000000140B2E030(pfDone, pContext);
    FileInfo_140B2DA50 tInfo;
    const unsigned char nError = sub_0000000140B32AE0((Paths_140B2DA50*)tOp->pTact->tPaths, szPath, &tInfo);
    if (nError != 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Unable to lookup file with path %s. Error(%u) : %s", szPath, (unsigned int)nError, g_0000000141D1C640[nError]);
        tOp->Finish((unsigned char)nError);
    }
    else
        sub_0000000140B372B0(tOp.pOp, &tInfo, pBuffer, nOffset, nSize, nMode, nFlags, false, nullptr);
    return tOp->nId;
}
