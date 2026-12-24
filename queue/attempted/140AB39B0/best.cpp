#include <intrin.h>
struct OpId { unsigned long long n; };

void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Tact_140AB39B0;

// A reference-counted async operation.
struct Op_140AB39B0
{
    virtual void Slot0();
    virtual void Destroy();                 // 0x08

    long volatile nRefs;                    // 0x08
    char pad_000C[4];
    Tact_140AB39B0* pTact;                          // 0x10
    OpId nId;                 // 0x18
    void (*pfDone)(void* pContext, Tact_140AB39B0* pTact, OpId nId);   // 0x20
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
struct LockedOp_140AB39B0
{
    Op_140AB39B0* pOp;
    void** pLock;

    ~LockedOp_140AB39B0()
    {
        if (pLock)
            *pLock = nullptr;
        if (pOp && _InterlockedExchangeAdd(&pOp->nRefs, -1) == 1)
            pOp->Destroy();
    }
    Op_140AB39B0* operator->() const { return pOp; }
};

struct Key_140AB39B0
{
    unsigned char aBytes[16];               // 0x00
    unsigned int nSize;                     // 0x10
};

// What a read of a file needs to know about it.
struct FileInfo_140AB39B0
{
    Key_140AB39B0 tContentKey;                      // 0x00
    Key_140AB39B0 tEncodedKey;                      // 0x14
    const char* szEncoding;                 // 0x28
    unsigned char nKind;                    // 0x30
    bool bFlag;                             // 0x31
    void* pExtra;                           // 0x38
};

struct Tracker_140AB39B0
{
    __declspec(noalias) LockedOp_140AB39B0 sub_0000000140AB4050(void (*pfDone)(void*, Tact_140AB39B0*, OpId), void* pContext);   // 0x0000000140AB4050
};
struct Paths_140AB39B0;
unsigned char sub_0000000140AB8B20(Paths_140AB39B0* pPaths, const char* szPath, FileInfo_140AB39B0* pInfo);   // 0x0000000140AB8B20
void sub_0000000140ABD2F0(Op_140AB39B0* pOp, const FileInfo_140AB39B0* pInfo, void* pBuffer, unsigned int nOffset, unsigned int nSize, unsigned char nMode, unsigned int nFlags, bool bFlag, void* pExtra);   // 0x0000000140ABD2F0
extern const char* g_0000000141C2D480[];   // 0x0000000141C2D480
extern const OpId g_00000001415C0F40;   // 0x00000001415C0F40

struct Tact_140AB39B0
{
    void* p0000;
    Tracker_140AB39B0 tOps;                         // 0x08
    char pad_0009[0x2B7];
    char tPaths[1];                         // 0x2C0
};

inline OpId Start(Tact_140AB39B0* pTact, const char* szPath, void* pBuffer, unsigned int nOffset, unsigned int nSize, void (*pfDone)(void*, Tact_140AB39B0*, OpId), void* pContext, unsigned char nMode, unsigned int nFlags)
{
    const LockedOp_140AB39B0 tOp = pTact->tOps.sub_0000000140AB4050(pfDone, pContext);
    FileInfo_140AB39B0 tInfo;
    const unsigned char nError = sub_0000000140AB8B20((Paths_140AB39B0*)tOp->pTact->tPaths, szPath, &tInfo);
    if (nError != 0)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to lookup file with path %s. Error(%u) : %s", szPath, (unsigned int)nError, g_0000000141C2D480[nError]);
        tOp->Finish((unsigned char)nError);
    }
    else
        sub_0000000140ABD2F0(tOp.pOp, &tInfo, pBuffer, nOffset, nSize, nMode, nFlags, false, nullptr);
    return tOp->nId;
}

// Starts reading a span of a file by its path; the operation's id comes back.
// 0x0000000140AB39B0
OpId sub_0000000140AB39B0(Tact_140AB39B0* pTact, const char* szPath, void* pBuffer, unsigned int nOffset, unsigned int nSize, void (*pfDone)(void*, Tact_140AB39B0*, OpId), void* pContext, unsigned char nMode, unsigned int nFlags)
{
    if (!pTact)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to start an async file span read. Invalid tact instance.");
        return g_00000001415C0F40;
    }
    const LockedOp_140AB39B0 tOp = pTact->tOps.sub_0000000140AB4050(pfDone, pContext);
    FileInfo_140AB39B0 tInfo;
    const unsigned char nError = sub_0000000140AB8B20((Paths_140AB39B0*)tOp->pTact->tPaths, szPath, &tInfo);
    if (nError != 0)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Unable to lookup file with path %s. Error(%u) : %s", szPath, (unsigned int)nError, g_0000000141C2D480[nError]);
        tOp->Finish((unsigned char)nError);
    }
    else
        sub_0000000140ABD2F0(tOp.pOp, &tInfo, pBuffer, nOffset, nSize, nMode, nFlags, false, nullptr);
    return tOp->nId;
}
