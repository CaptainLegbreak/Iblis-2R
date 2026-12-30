#include <atomic>
#include <intrin.h>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

// The name of a stored block: the first nine bytes of its hash.
struct Key_140AE4380
{
    unsigned char aBytes[9];                // 0x00
};

struct Table_140AE4380
{
    char pad00[0x20];
    unsigned int nCapacity;                 // 0x20: a power of two

    __forceinline bool Has(const Key_140AE4380& tKey);
};
int sub_0000000140AF3110(Table_140AE4380* pTable, const Key_140AE4380* pKey, unsigned int nBucket);   // 0x0000000140AF3110

__forceinline bool Table_140AE4380::Has(const Key_140AE4380& tKey)
{
    return sub_0000000140AF3110(this, &tKey, (nCapacity - 1) & *reinterpret_cast<const unsigned int*>(tKey.aBytes)) != -1;
}

// Holds its own address while taken.
struct SpinLock_140AE4380
{
    std::atomic<void*> pOwner;              // 0x00

    __forceinline void Lock()
    {
        while (pOwner.exchange(&pOwner))
        {
            do
            {
                _mm_pause();
            }
            while (pOwner.load());
        }
    }
    __forceinline void Unlock() { pOwner.store(nullptr, std::memory_order_release); }
};

struct SpinGuard_140AE4380
{
    SpinLock_140AE4380& tLock;

    __forceinline SpinGuard_140AE4380(SpinLock_140AE4380& t) : tLock(t) { tLock.Lock(); }
    __forceinline ~SpinGuard_140AE4380() { tLock.Unlock(); }
};

struct Block_140AE4380
{
    void* pData;                            // 0x00
    unsigned int nSize;                     // 0x08
};
// Lets readers in, but makes them wait for the event while a writer has the turn.
struct Gate_140AE4380
{
    char pad00[0x70];
    unsigned long long nHitBytes;           // 0x70
    unsigned long long nMissBytes;          // 0x78
    Table_140AE4380 tKnown;                 // 0x80
    char padA4[0xB0 - 0xA4];
    SpinLock_140AE4380 tKnownLock;          // 0xB0
    char padB8[0xD0 - 0xB8];
    _RTL_SRWLOCK tLock;                     // 0xD0
    void* hTurn;                            // 0xD8
    std::atomic<int> nWaiting;              // 0xE0
    unsigned char nTurn;                    // 0xE4
    bool bFair;                             // 0xE5
    bool bRead;                             // 0xE6

    void Count2(const Key_140AE4380& tSource, const Block_140AE4380& tBlock) { if (bFair) Count(tSource, tBlock); }
    __forceinline void Count(const Key_140AE4380& tSource, const Block_140AE4380& tBlock)
    {
        bRead = true;
        const Key_140AE4380 tKey = tSource;
        SpinGuard_140AE4380 tGuard(tKnownLock);
        const unsigned long long nSize = tBlock.nSize;
        if (tKnown.Has(tKey))
        {
            nHitBytes += nSize;
            return;
        }
        nMissBytes += nSize;
    }
};

struct ReadLock_140AE4380
{
    Gate_140AE4380* pGate;
    bool bLocked;

    __forceinline ReadLock_140AE4380(Gate_140AE4380* p) : pGate(p), bLocked(false)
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
    __forceinline ~ReadLock_140AE4380()
    {
        if (!pGate)
            return;
        if (bLocked)
            Unlock();
    }
    __forceinline bool IsFair() const { return pGate && pGate->bFair; }
    __forceinline void Count(const Key_140AE4380& tKey, const Block_140AE4380& tBlock)
    {
        if (pGate && pGate->bFair)
            pGate->Count(tKey, tBlock);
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

__forceinline void CountIn(Gate_140AE4380* p, const Key_140AE4380& tKey, const Block_140AE4380& tBlock) { if (!p) return; if (!p->bFair) return; p->Count(tKey, tBlock); }
struct Store_140AE4380
{
    char pad000[0x28];
    int nMode;                              // 0x028
    char pad02C[0x68 - 0x2C];
    bool bOpen;                             // 0x068
    char pad069[0xA38 - 0x69];
    Gate_140AE4380* pGate;                  // 0xA38
};

int sub_0000000140AE3730(Store_140AE4380* pStore, const Key_140AE4380* pKey, unsigned int nFlags, Block_140AE4380* pBlock);   // 0x0000000140AE3730

// Looks a block up in an open store, as a reader, and counts its size as known or new. 6 for a store that is not open,
// 5 for one in the wrong mode.
// 0x0000000140AE4380
int sub_0000000140AE4380(Store_140AE4380* pStore, const Key_140AE4380* pKey, unsigned int nFlags)
{
    if (!pStore || !pStore->bOpen)
        return 6;
    if (pStore->nMode == 2)
        return 5;
    ReadLock_140AE4380 tLock(pStore->pGate);
    Block_140AE4380 tBlock;
    const int nResult = sub_0000000140AE3730(pStore, pKey, nFlags, &tBlock);
    if (nResult == 0)
    {
        for (int nOnce = 1; nOnce; --nOnce) {}
        tLock.Count(*pKey, tBlock);
    }
    return nResult;
}
