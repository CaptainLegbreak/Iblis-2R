#include <atomic>
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* hHandle, unsigned long nMilliseconds);

// Lets readers in, but makes them wait for the event while a writer has the turn.
struct Gate_140B5C9D0
{
    char pad00[0xD0];
    _RTL_SRWLOCK tLock;                     // 0xD0
    void* hTurn;                            // 0xD8
    std::atomic<int> nWaiting;              // 0xE0
    unsigned char nTurn;                    // 0xE4
    bool bFair;                             // 0xE5
};

struct ReadLock_140B5C9D0
{
    Gate_140B5C9D0* pGate;
    bool bLocked;

    __forceinline ReadLock_140B5C9D0(Gate_140B5C9D0* p) : pGate(p), bLocked(false)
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
    __forceinline ~ReadLock_140B5C9D0()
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

struct Store_140B5C9D0
{
    char pad000[0x58];
    char tTable[0x68 - 0x58];               // 0x058
    bool bOpen;                             // 0x068
    char pad069[0xA38 - 0x69];
    Gate_140B5C9D0* pGate;                  // 0xA38
};

// The name of a stored block: the first nine bytes of its hash.
struct Key_140B66C60
{
    unsigned char aBytes[9];                // 0x00
};

// Bytes of a block: where they start and how many there are.
struct Range_140B5C9D0
{
    unsigned long long nOffset;             // 0x00
    unsigned int nSize;                     // 0x08
    Range_140B5C9D0(unsigned long long n, unsigned int c) : nOffset(n), nSize(c) {}
};
struct Owner_140B66C60;
int sub_0000000140B66C60(Owner_140B66C60* pOwner, const unsigned char* pKey, void* pUnused, bool bFlag, void* pArg5, int nArg6, void* pArg7, const Range_140B5C9D0& tArg8);   // 0x0000000140B66C60

// Finds which ranges of a block an open store holds, as a reader. The 30 bytes of header in front of every stored block
// are added on the way in and taken off on the way out. 6 for a store that is not open.
// 0x0000000140B5C9D0
int sub_0000000140B5C9D0(Store_140B5C9D0* pStore, bool bFlag, const Key_140B66C60* pKey, Range_140B5C9D0* pRanges, unsigned int nMaximum, unsigned int* pCount, const Range_140B5C9D0* pWanted)
{
    if (!pStore || !pStore->bOpen)
        return 6;
    const unsigned long long nOffset = pWanted->nOffset + 30;
    ReadLock_140B5C9D0 tLock(pStore->pGate);
    const Range_140B5C9D0& tStored = Range_140B5C9D0(nOffset, pWanted->nSize);
    *pCount = 0;
    int nResult = sub_0000000140B66C60((Owner_140B66C60*)pStore->tTable, pKey->aBytes, (void*)(unsigned long long)pWanted->nSize, bFlag, pRanges, nMaximum, pCount, tStored);
    if (nResult != 0)
        return nResult;
    const unsigned int nCount = *pCount < nMaximum ? *pCount : nMaximum;
    for (unsigned int i = 0; i < nCount; ++i)
        pRanges[i].nOffset -= 30;
    return 0;
}
