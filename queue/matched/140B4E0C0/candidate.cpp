#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

// Lets readers in, but makes them wait for the event while a writer has the turn.
struct Gate_140B4E0C0
{
    char pad00[0xD0];
    _RTL_SRWLOCK tLock;                     // 0xD0
    void* hTurn;                            // 0xD8
    std::atomic<int> nWaiting;              // 0xE0
    unsigned char nTurn;                    // 0xE4
    bool bFair;                             // 0xE5
};

struct ReadLock_140B4E0C0
{
    Gate_140B4E0C0* pGate;
    bool bLocked;

    __forceinline ReadLock_140B4E0C0(Gate_140B4E0C0* p) : pGate(p), bLocked(false)
    {
        if (pGate)
        {
            Lock();
            if (pGate->bFair)
            {
                while (pGate->nTurn == 1)
                {
                    pGate->nWaiting.fetch_add(1);
                    Unlock();
                    WaitForSingleObject(pGate->hTurn, 0xFFFFFFFF);
                    Lock();
                }
            }
        }
    }
    __forceinline ~ReadLock_140B4E0C0()
    {
        if (pGate && bLocked)
            Unlock();
    }
    __forceinline void Lock()
    {
        AcquireSRWLockShared(&pGate->tLock);
        bLocked = true;
    }
    __forceinline void Unlock()
    {
        ReleaseSRWLockShared(&pGate->tLock);
        bLocked = false;
    }
};

struct Store_140B4E0C0
{
    char pad000[0x58];
    char tTable[0x68 - 0x58];               // 0x058
    bool bOpen;                             // 0x068
    char pad069[0xA38 - 0x69];
    Gate_140B4E0C0* pGate;                  // 0xA38
};

unsigned int sub_0000000140B673F0(void* pTable);   // 0x0000000140B673F0
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

struct Session_140B4E0C0
{
    char pad00[0xD0];
    Store_140B4E0C0* pStore;                // 0xD0

    unsigned char Check();
};

inline unsigned int Status_140B4E0C0(Store_140B4E0C0* pStore)
{
    if (!pStore || !pStore->bOpen)
        return 6;
    ReadLock_140B4E0C0 tLock(pStore->pGate);
    return sub_0000000140B673F0(pStore->tTable);
}

// Asks the session's store for its status, as a reader, and turns that into the answer the callers know.
// 0x0000000140B4E0C0
unsigned char Session_140B4E0C0::Check()
{
    return sub_0000000140B31BB0(Status_140B4E0C0(pStore));
}
