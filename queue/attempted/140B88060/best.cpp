#include <string.h>
#include <atomic>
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
};
struct Request_140BCAB60;
struct Text_140BCAB60;
struct Store_140BCAB60
{
    bool sub_0000000140BCAB60(const Request_140BCAB60* pRequest, Text_140BCAB60* pName, Guard_140BC8ED0* pGuard);   // 0x0000000140BCAB60
};
struct UnknownFields_140B88060
{
    void* pFields;                          // 0x00

    UnknownFields_140B88060() : pFields(nullptr) {}
    ~UnknownFields_140B88060();   // 0x0000000140A02FE0
};
extern void* g_00000001416DE3E8[];   // 0x00000001416DE3E8

// A generated protobuf message.
struct Message_140B88060
{
    const void* pVtbl;                      // 0x00
    UnknownFields_140B88060 tUnknown;       // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    unsigned int nId;                       // 0x18

    __forceinline Message_140B88060() : pVtbl(g_00000001416DE3E8), nCachedSize(0) { memset(&nHasBits, 0, sizeof(nHasBits)); }
    __forceinline ~Message_140B88060() { pVtbl = g_00000001416DE3E8; }
    void set_nId(unsigned int n) { nHasBits |= 1; nId = n; }
};
struct Service_140B88060
{
    char unk0x000000[0xA8];
    char unk0x0000A8[0xF0 - 0xA8];
    Store_140BCAB60 tStore;                 // 0x0000F0
    char unk0x0000F1[0x50819C - 0xF1];
    // The state is an atomic: the image writes it with a locked exchange (xchg [rcx+50819Ch], eax at 0x140C38AA5).
    std::atomic<int> nState;                // 0x50819C
};
struct Manager_140B88060
{
    char unk0x000000[0x50B4A8];
    Service_140B88060* pSession;            // 0x50B4A8

    bool IsReady() const { return pSession && pSession->nState.load() == 1; }
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

// Asks the running service for the name of an entry by its number. Says whether there was one.
// 0x0000000140B88060
bool sub_0000000140B88060(unsigned long long nId, Text_140BCAB60* pName)
{
    Manager_140B88060* pManager = (Manager_140B88060*)sub_0000000140B8B7B0();
    if (!pManager->IsReady())
        return false;
    Service_140B88060* pSession = pManager->pSession;
    Message_140B88060 tRequest;
    tRequest.set_nId((unsigned int)nId);
    Guard_140BC8ED0 tGuard(0);
    return pSession->tStore.sub_0000000140BCAB60((const Request_140BCAB60*)&tRequest, pName, &tGuard);
}
