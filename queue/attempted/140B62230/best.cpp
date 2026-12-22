struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

typedef void (*Callback_140B62230)(void* pUser, void* pOwner, void* pValue);

struct Item_140B62230
{
    void* pValue;                           // 0x00
    char unk0x08[0x18 - 0x08];
    Callback_140B62230 pfnDone;             // 0x18
    void* pUser;                            // 0x20
    char unk0x28[0x48 - 0x28];
    void* p48;                              // 0x48
    char unk0x50[0x5C - 0x50];
    bool bFinished;                         // 0x5C
    char unk0x5D[0x88 - 0x5D];
    void* p88;                              // 0x88
};

struct Slot_140B62230
{
    unsigned long long nKey;                // 0x00
    Item_140B62230* pItem;                  // 0x08
};

inline unsigned long long Mix_140B62230(unsigned long long n)
{
    n = (n ^ (n >> 33)) * 0xFF51AFD7ED558CCDull;
    n = (n ^ (n >> 33)) * 0xC4CEB9FE1A85EC53ull;
    return n;
}

struct Owner_140B62230
{
    char unk0x00[0x08];
    void* pOwner;                           // 0x08
    char unk0x10[0x38 - 0x10];
    _RTL_SRWLOCK tLock;                     // 0x38
    char unk0x40[0x78 - 0x40];
    unsigned int* pBuckets;                 // 0x78
    Slot_140B62230* pSlots;                 // 0x80
    unsigned int* pNext;                    // 0x88
    char unk0x90[0x98 - 0x90];
    unsigned int nBuckets;                  // 0x98

    Slot_140B62230* Find(unsigned long long nKey)
    {
        unsigned long long nHash = Mix_140B62230(nKey);
        if (!pBuckets)
            return nullptr;
        unsigned int nIndex = pBuckets[((nHash >> 33) ^ (unsigned int)nHash) & (nBuckets - 1)];
        for (; nIndex != 0xFFFFFFFF; nIndex = pNext[nIndex])
        {
            if (pSlots[nIndex].nKey == nKey)
                break;
        }
        if (nIndex == 0xFFFFFFFF)
            return nullptr;
        return &pSlots[nIndex];
    }

    void Finish(void* pUnused, unsigned long long nKey);
};

// Marks the item for the key finished and, when nothing is left pending on it, calls its completion callback outside
// the lock.
// 0x0000000140B62230
void Owner_140B62230::Finish(void* pUnused, unsigned long long nKey)
{
    AcquireSRWLockExclusive(&tLock);
    Slot_140B62230* pSlot = Find(nKey);
    if (pSlot)
    {
        Item_140B62230* pItem = pSlot->pItem;
        if (pItem)
        {
            pItem->bFinished = true;
            if (!pItem->p48 && !pItem->p88)
            {
                Callback_140B62230 pfnDone = pItem->pfnDone;
                void* pUser = pItem->pUser;
                void* pValue = pItem->pValue;
                ReleaseSRWLockExclusive(&tLock);
                if (pfnDone)
                    pfnDone(pUser, pOwner, pValue);
                return;
            }
        }
    }
    ReleaseSRWLockExclusive(&tLock);
}
