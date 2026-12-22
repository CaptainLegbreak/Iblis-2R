struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockShared(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockShared(_RTL_SRWLOCK* pLock);

struct Shared_140F04E40
{
    char aUnknown00[0x10];
    unsigned int nThreads;                  // 0x10
    char aUnknown14[0x0C];
    _RTL_SRWLOCK tLock;                     // 0x20
    char aUnknown28[0x08];
    unsigned char* pFlags;                  // 0x30
};

// Takes the lock shared only when more than one thread can touch the data.
struct SharedLock_140F04E40
{
    Shared_140F04E40** ppShared;
    explicit SharedLock_140F04E40(Shared_140F04E40** pp) : ppShared(pp)
    {
        if ((*ppShared)->nThreads > 1)
            AcquireSRWLockShared(&(*ppShared)->tLock);
    }
    ~SharedLock_140F04E40()
    {
        if ((*ppShared)->nThreads > 1)
            ReleaseSRWLockShared(&(*ppShared)->tLock);
    }
    long long aRest[1];                    // the size is inferred from the frame
};

struct World_140F04E40
{
    char aUnknown000[0x290];
    Shared_140F04E40* pShared;              // 0x290
};

struct Object_140F04E40
{
    char aUnknown00[0x38];
    int nIndex;                             // 0x38
    char aUnknown3C[0x90 - 0x3C];
    World_140F04E40* pWorld;                // 0x90
    char aUnknown98[0xAC - 0x98];
    unsigned int nFlags;                    // 0xAC
};

// Stores bits 1-3 of the flags on the object and, under the shared lock, clears them (setting the other two of the
// three) in the object's slot of the world's flag bytes.
// 0x0000000140F04E40
void sub_0000000140F04E40(Object_140F04E40* pObject, unsigned int nFlags)
{
    pObject->nFlags &= ~0xEu;
    unsigned int nBits = nFlags & 0xE;
    pObject->nFlags |= nBits;
    int nIndex = pObject->nIndex;
    if (nIndex < 0)
        return;
    SharedLock_140F04E40 tLock(&pObject->pWorld->pShared);
    unsigned char* pFlags = pObject->pWorld->pShared->pFlags;
    unsigned int nSlot = pObject->nIndex;
    pFlags[nSlot] = (pFlags[nSlot] | 0xE) & ~(unsigned char)nBits;
}
