#include <atomic>
#include <cstring>
#include <new>
#pragma intrinsic(memcmp)
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

// Lets readers in, but makes them wait for the event while a writer has the turn.
struct Gate_140B4D350
{
    char pad00[0xD0];
    _RTL_SRWLOCK tLock;                     // 0xD0
    void* hTurn;                            // 0xD8
    std::atomic<int> nWaiting;              // 0xE0
    unsigned char nTurn;                    // 0xE4
    bool bFair;                             // 0xE5
};

struct ReadLock_140B4D350
{
    Gate_140B4D350* pGate;
    bool bLocked;

    __forceinline ReadLock_140B4D350(Gate_140B4D350* p) : pGate(p), bLocked(false)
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
    __forceinline ~ReadLock_140B4D350()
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

struct Store_140B4D350
{
    char pad000[0x58];
    char tTable[0x68 - 0x58];               // 0x058
    bool bOpen;                             // 0x068
    char pad069[0xA38 - 0x69];
    Gate_140B4D350* pGate;                  // 0xA38
};

struct IAllocator_140B31FB0
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Adapter_140B2F040;
Adapter_140B2F040* sub_0000000140B2F040();   // 0x0000000140B2F040
unsigned char sub_0000000140B31BB0(unsigned int nGroup);   // 0x0000000140B31BB0

// The name of a stored file.
struct Key_140B4D350
{
    unsigned long long aWords[2];
};
extern const Key_140B4D350 g_00000001416A7460;   // 0x00000001416A7460

// What the store says of one file.
struct Found_140B4D350
{
    unsigned long long nSize;               // 0x00
    unsigned long long nOffset;             // 0x08
    int nKind;                              // 0x10

    Found_140B4D350() : nSize(0), nOffset(0), nKind(0) {}
};
unsigned int sub_0000000140B66FD0(void* pTable, const Key_140B4D350* pKeys, unsigned int nCount, Found_140B4D350* pFound);   // 0x0000000140B66FD0

struct Array_140B4D350
{
    IAllocator_140B31FB0* pAllocator;       // 0x00
    Found_140B4D350* pData;                 // 0x08
    unsigned int nSize;                     // 0x10
    unsigned int nCapacity;                 // 0x14

    __forceinline Array_140B4D350(unsigned int nCount) : pAllocator((IAllocator_140B31FB0*)sub_0000000140B2F040()), pData(nullptr), nSize(0), nCapacity(0)
    {
        Resize(nCount);
    }
    __forceinline ~Array_140B4D350() { pAllocator->Free(pData); }

    __forceinline void Reallocate(unsigned long long nNew)
    {
        Found_140B4D350* pNew = (Found_140B4D350*)pAllocator->Allocate(nNew * sizeof(Found_140B4D350), 8);
        unsigned long long nCount = nSize;
        if (nCount)
            memcpy(pNew, pData, nCount * sizeof(Found_140B4D350));
        pAllocator->Free(pData);
        pData = pNew;
        nCapacity = (unsigned int)nNew;
    }
    __forceinline void Reserve(unsigned int nMinCapacity)
    {
        unsigned int nOld = nCapacity;
        if (nMinCapacity > nOld)
        {
            unsigned int nGrown = nOld + (nOld >> 1);
            unsigned int nMin = 8;
            const unsigned int& nWanted = nMinCapacity > nGrown ? nMinCapacity : nGrown;
            Reallocate(nWanted >= nMin ? nWanted : nMin);
        }
    }
    __forceinline void Resize(unsigned int nCount)
    {
        Reserve(nCount);
        Found_140B4D350* p = pData + nSize;
        Found_140B4D350* pEnd = p + (nCount - nSize);
        for (; p < pEnd; ++p)
            new (p) Found_140B4D350();
        nSize = nCount;
    }
};

struct Progress_140B4D350
{
    unsigned long long nDone;               // 0x00
    unsigned long long nReady;              // 0x08
    unsigned long long nSize;               // 0x10
    unsigned long long nOffset;             // 0x18
    unsigned long long nTotal;              // 0x20
};
struct State_140B4D350
{
    int nState;                             // 0x00
    Progress_140B4D350 tProgress;           // 0x08
};
struct File_140B4D350
{
    char pad00[0x48];
    State_140B4D350 tState;                 // 0x48
};

struct Session_140B4D350
{
    char pad00[0xD0];
    Store_140B4D350* pStore;                // 0xD0

    unsigned char Query(const Key_140B4D350* pKeys, unsigned int nCount, File_140B4D350* pFiles);
};

inline bool IsNull_140B4D350(const Key_140B4D350& tKey)
{
    return memcmp(&tKey, &g_00000001416A7460, sizeof(tKey)) == 0;
}

inline unsigned int Find_140B4D350(Store_140B4D350* pStore, const Key_140B4D350* pKeys, unsigned int nCount, Found_140B4D350* pFound)
{
    if (!pStore || !pStore->bOpen)
        return 6;
    ReadLock_140B4D350 tLock(pStore->pGate);
    return sub_0000000140B66FD0(pStore->tTable, pKeys, nCount, pFound);
}

inline void Set_140B4D350(const Found_140B4D350& tFound, const Key_140B4D350& tKey, State_140B4D350& tState)
{
    tState.tProgress = Progress_140B4D350();
    if (IsNull_140B4D350(tKey))
    {
        tState.nState = 0;
        return;
    }
    switch (tFound.nKind)
    {
    case 0:
        tState.nState = 0;
        break;
    case 1:
    case 2:
        tState.nState = 1;
        break;
    case 3:
        tState.nState = 2;
        break;
    }
    if (tState.nState != 0)
    {
        tState.tProgress.nSize = tFound.nSize;
        tState.tProgress.nTotal = tFound.nSize;
        tState.tProgress.nOffset = tFound.nOffset;
    }
}

// Asks the session's store about a list of files, as a reader, and notes for each one where it stands.
// 0x0000000140B4D350
unsigned char Session_140B4D350::Query(const Key_140B4D350* pKeys, unsigned int nCount, File_140B4D350* pFiles)
{
    Array_140B4D350 tFound(nCount);
    unsigned int nError = Find_140B4D350(pStore, pKeys, nCount, tFound.pData);
    if (nError != 0)
        return sub_0000000140B31BB0(nError);
    for (unsigned int i = 0; i < nCount; ++i)
        Set_140B4D350(tFound.pData[i], pKeys[i], pFiles[i].tState);
    return 0;
}
