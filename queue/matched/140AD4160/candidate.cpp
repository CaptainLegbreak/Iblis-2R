#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

// Lets readers in, but makes them wait for the event while a writer has the turn.
struct Gate_140AD4160
{
    char pad00[0xD0];
    _RTL_SRWLOCK tLock;                     // 0xD0
    void* hTurn;                            // 0xD8
    std::atomic<int> nWaiting;              // 0xE0
    unsigned char nTurn;                    // 0xE4
    bool bFair;                             // 0xE5
};

struct ReadLock_140AD4160
{
    Gate_140AD4160* pGate;
    bool bLocked;

    __forceinline ReadLock_140AD4160(Gate_140AD4160* p) : pGate(p), bLocked(false)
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
    __forceinline ~ReadLock_140AD4160()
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

struct Store_140AD4160
{
    char pad000[0x58];
    char tTable[0x68 - 0x58];               // 0x058
    bool bOpen;                             // 0x068
    char pad069[0xA38 - 0x69];
    Gate_140AD4160* pGate;                  // 0xA38
};

unsigned int sub_0000000140AED480(void* pTable);   // 0x0000000140AED480
unsigned char sub_0000000140AB7BF0(unsigned int nGroup);   // 0x0000000140AB7BF0

struct Session_140AD4160
{
    char pad00[0xD0];
    Store_140AD4160* pStore;                // 0xD0

    unsigned char Check();
};

inline unsigned int Status_140AD4160(Store_140AD4160* pStore)
{
    if (!pStore || !pStore->bOpen)
        return 6;
    ReadLock_140AD4160 tLock(pStore->pGate);
    return sub_0000000140AED480(pStore->tTable);
}

// Asks the session's store for its status, as a reader, and turns that into the answer the callers know.
// 0x0000000140AD4160
unsigned char Session_140AD4160::Check()
{
    return sub_0000000140AB7BF0(Status_140AD4160(pStore));
}
