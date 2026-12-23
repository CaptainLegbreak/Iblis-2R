#include <string.h>
#include <atomic>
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
    Guard_140C44300* Self() { return this; }
};
struct Request_140C459E0;
struct Text_140C459E0;
int sub_0000000140C459E0(void* pStore, const Request_140C459E0* pRequest, Text_140C459E0* pName, Guard_140C44300* pGuard, bool bArg);   // 0x0000000140C459E0
struct UnknownFields_140C02D80
{
    void* pFields;                          // 0x00

    UnknownFields_140C02D80() : pFields(nullptr) {}
    ~UnknownFields_140C02D80();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

// A generated protobuf message.
struct Message_140C02D80
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C02D80 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18
    unsigned int nKind;                     // 0x1C
    unsigned int nLimit;                    // 0x20

    __forceinline Message_140C02D80() : pVtbl(g_00000001417CBF80), nCachedSize(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Message_140C02D80() { pVtbl = g_00000001417CBF80; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
    void set_nKind(unsigned int n) { nHasBits |= 2; nKind = n; }
    void set_nLimit(unsigned int n) { nHasBits |= 4; nLimit = n; }
};
struct Service_140C02D80
{
    char unk0x000000[0xA8];
    unsigned int nRegion;                   // 0x0000A8
    char unk0x0000AC[0xF0 - 0xAC];
    char tStore[1];                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140C02D80
{
    char unk0x000000[0x50B4A8];
    Service_140C02D80* pSession;            // 0x50B4A8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// Asks the running service for the name of an account by its number. Says whether there was one.
// 0x0000000140C02D80
bool sub_0000000140C02D80(unsigned long long nId, Text_140C459E0* pName)
{
    Manager_140C02D80* pManager = (Manager_140C02D80*)sub_0000000140C062C0();
    if (!pManager->IsReady())
        return false;
    Service_140C02D80* pSession = pManager->pSession;
    Message_140C02D80 tRequest;
    const unsigned int nRegion = pSession->nRegion;
    tRequest.set_nId((unsigned int)nId);
    tRequest.set_nKind(nRegion);
    tRequest.set_nLimit(100);
    return sub_0000000140C459E0(pSession->tStore, (const Request_140C459E0*)&tRequest, pName, Guard_140C44300(1).Self(), false) == 2;
}
