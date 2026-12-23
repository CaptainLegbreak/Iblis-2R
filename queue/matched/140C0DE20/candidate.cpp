#include <atomic>
#include <string.h>
struct _RTL_SRWLOCK;
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, long, long*);
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK*);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK*);
struct Lock_140C44300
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
struct ReadHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    ReadHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~ReadHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockReader();
    }
};
struct WriteHold_140C44300
{
    Lock_140C44300* pLock;                  // 0x00
    bool bOwns;                             // 0x08

    WriteHold_140C44300() : pLock(nullptr), bOwns(false) {}
    ~WriteHold_140C44300()
    {
        if (bOwns)
            pLock->UnlockWriter();
    }
};
// Holds the lock of a store for one lookup.
struct Guard_140C44300
{
    ReadHold_140C44300 tReader;             // 0x00
    WriteHold_140C44300 tWriter;            // 0x10
    unsigned int nKind;                     // 0x20
    unsigned int nMode;                     // 0x24
    bool bDirty;                            // 0x28

    Guard_140C44300(unsigned int nLockKind) : nKind(nLockKind), nMode(2), bDirty(false) {}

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
struct UnknownFields_140C0DE20
{
    void* pFields;                          // 0x00

    UnknownFields_140C0DE20() : pFields(nullptr) {}
    ~UnknownFields_140C0DE20();   // 0x0000000140A7CCF0
};
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// The base of the generated protobuf messages.
struct MessageBase_140C0DE20
{
    const void* pVtbl;                      // 0x00

    __forceinline MessageBase_140C0DE20() : pVtbl(g_000000014176C5F0) {}
    __forceinline ~MessageBase_140C0DE20() { pVtbl = g_000000014176C5F0; }
};
// A message with one number.
struct Request_140C0DE20 : MessageBase_140C0DE20
{
    UnknownFields_140C0DE20 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Request_140C0DE20() : nCachedSize(0) { pVtbl = g_00000001417CBD98; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Request_140C0DE20() { pVtbl = g_00000001417CBD98; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
};
// A message with three numbers.
struct Response_140C0DE20 : MessageBase_140C0DE20
{
    UnknownFields_140C0DE20 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int aFields[3];                // 0x18  the id, the kind and the limit

    __forceinline Response_140C0DE20() : nCachedSize(0) { aFields[0] = 0; aFields[1] = 0; aFields[2] = 0; pVtbl = g_00000001417CBF80; memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Response_140C0DE20() { pVtbl = g_00000001417CBF80; }
};
struct Store_140C0DE20
{
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) bool sub_0000000140C466A0(const Request_140C0DE20* pRequest, Response_140C0DE20* pResponse, Guard_140C44300* pGuard);   // 0x0000000140C466A0
};
struct Session_140C0DE20
{
    char unk0x000000[0xF0];
    Store_140C0DE20 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct AccountStorage_140C0DE20
{
    char unk0x0000[0x2AF8];
    Session_140C0DE20* pSession;            // 0x2AF8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};

// Finds the number that belongs to an account's number. Says whether there was one.
// 0x0000000140C0DE20
bool sub_0000000140C0DE20(AccountStorage_140C0DE20* pThis, unsigned int nId, unsigned long long* pResult)
{
    bool bFound = false;
    if (pThis->IsReady())
    {
        Request_140C0DE20 tRequest;
        tRequest.set_nId(nId);
        Response_140C0DE20 tResponse;
        Guard_140C44300 tGuard(0);
        if (pThis->pSession->tStore.sub_0000000140C466A0(&tRequest, &tResponse, &tGuard))
        {
            tGuard.Unlock();
            *pResult = tResponse.aFields[0];
            bFound = true;
        }
    }
    return bFound;
}
