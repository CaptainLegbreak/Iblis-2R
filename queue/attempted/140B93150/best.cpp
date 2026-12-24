#include <atomic>
#include <string.h>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Lock_140BC8ED0
{
    void* pLock;                            // 0x00
    unsigned long long nReaders;            // 0x08
    void* hSemaphore;                       // 0x10

    void UnlockReader()
    {
        AcquireSRWLockExclusive((_RTL_SRWLOCK*)this);
        if (--nReaders == 0)
            ReleaseSemaphore(hSemaphore, 1, nullptr);
        ReleaseSRWLockExclusive((_RTL_SRWLOCK*)this);
    }
    void UnlockWriter() { ReleaseSemaphore(hSemaphore, 1, nullptr); }
};
struct ReadHold_140BC8ED0
{
    Lock_140BC8ED0* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    ReadHold_140BC8ED0() : pLock(nullptr), bOwns(false) {}
    ~ReadHold_140BC8ED0()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};
struct WriteHold_140BC8ED0
{
    Lock_140BC8ED0* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    WriteHold_140BC8ED0() : pLock(nullptr), bOwns(false) {}
    ~WriteHold_140BC8ED0()
    {
        if (bOwns)
            pLock->UnlockWriter();
    }
};
// Holds the lock of a store for one lookup.
struct Guard_140BC8ED0
{
    ReadHold_140BC8ED0 tReader;             // 0x00
    WriteHold_140BC8ED0 tWriter;            // 0x10
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    Guard_140BC8ED0(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}

    // Lets go of the lock that was taken for the lookup.
    void Unlock()
    {
        if (nMode == 0)
        {
            if (bDirty)
            {
                tReader.pLock->UnlockReader();
                tReader.bOwns = false;
            }
        }
        else if (nMode == 1)
        {
            if (bDirty)
            {
                tWriter.pLock->UnlockWriter();
                tWriter.bOwns = false;
            }
        }
    }
};
struct UnknownFields_140B93150
{
    void* pFields;                          // 0x00

    UnknownFields_140B93150() : pFields(nullptr) {}
    ~UnknownFields_140B93150();   // 0x0000000140A02FE0
};
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

// The base of the generated protobuf messages.
struct MessageBase_140B93150
{
    const void* pVtbl;                      // 0x00

    __forceinline MessageBase_140B93150() : pVtbl(g_000000014167F0C8) {}
    __forceinline ~MessageBase_140B93150() { pVtbl = g_000000014167F0C8; }
};
// A message with one number.
struct Request_140B93150 : MessageBase_140B93150
{
    UnknownFields_140B93150 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Request_140B93150() : nCachedSize(0) { pVtbl = g_00000001416DE3E8; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Request_140B93150() { pVtbl = g_00000001416DE3E8; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
};
// A message with three numbers.
struct Response_140B93150 : MessageBase_140B93150
{
    UnknownFields_140B93150 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18  the id, the kind and the limit

    __forceinline Response_140B93150() : nCachedSize(0) { aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; pVtbl = g_00000001416DE220; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Response_140B93150() { pVtbl = g_00000001416DE220; }
};
struct Store_140B93150
{
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) bool sub_0000000140BCB270(const Request_140B93150* pRequest, Response_140B93150* pResponse, Guard_140BC8ED0* pGuard);   // 0x0000000140BCB270
};
struct Session_140B93150
{
    char unk0x000000[0xF0];
    Store_140B93150 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140B93150
{
    char unk0x0000[0x2AF8];
    Session_140B93150* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Finds the number that belongs to an account's number. Says whether there was one.
// 0x0000000140B93150
bool sub_0000000140B93150(AccountStorage_140B93150* pThis, unsigned int nId, unsigned long long* pResult)
{
    bool bFound = false;
    if (pThis->IsReady())
    {
        Request_140B93150 tRequest;
        tRequest.set_nId(nId);
        Response_140B93150 tResponse;
        Guard_140BC8ED0 tGuard(0);
        if (pThis->pSession->tStore.sub_0000000140BCB270(&tRequest, &tResponse, &tGuard))
        {
            tGuard.Unlock();
            *pResult = tResponse.aFields[0];
            bFound = true;
        }
    }
    return bFound;
}
