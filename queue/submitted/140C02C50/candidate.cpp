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
};
struct Request_140C45F90;
struct Text_140C45F90;
struct Store_140C45F90
{
    bool sub_0000000140C45F90(const Request_140C45F90* pRequest, Text_140C45F90* pName, Guard_140C44300* pGuard);   // 0x0000000140C45F90
};
struct UnknownFields_140C02C50
{
    void* pFields;                          // 0x00

    UnknownFields_140C02C50() : pFields(nullptr) {}
    ~UnknownFields_140C02C50();   // 0x0000000140A7CCF0
};
extern void* g_00000001417CBD98[];   // 0x00000001417CBD98

// A generated protobuf message.
struct Message_140C02C50
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140C02C50 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Message_140C02C50() : pVtbl(g_00000001417CBD98), nCachedSize(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Message_140C02C50() { pVtbl = g_00000001417CBD98; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
};
struct Service_140C02C50
{
    char unk0x000000[0xA8];
    char unk0x0000A8[0xF0 - 0xA8];
    Store_140C45F90 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140C02C50
{
    char unk0x000000[0x50B4A8];
    Service_140C02C50* pSession;            // 0x50B4A8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

// Asks the running service for the name of an entry by its number. Says whether there was one.
// 0x0000000140C02C50
bool sub_0000000140C02C50(unsigned long long nId, Text_140C45F90* pName)
{
    Manager_140C02C50* pManager = (Manager_140C02C50*)sub_0000000140C062C0();
    if (!pManager->IsReady())
        return false;
    Service_140C02C50* pSession = pManager->pSession;
    Message_140C02C50 tRequest;
    tRequest.set_nId((unsigned int)nId);
    Guard_140C44300 tGuard(0);
    return pSession->tStore.sub_0000000140C45F90((const Request_140C45F90*)&tRequest, pName, &tGuard);
}
