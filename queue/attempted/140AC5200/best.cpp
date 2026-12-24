struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* SRWLock);
extern "C" unsigned __int64 _byteswap_uint64(unsigned __int64);
#pragma intrinsic(_byteswap_uint64)

struct Handle_140AC5200
{
    void* pOwner;                           // 0x00
    unsigned long long nId;                 // 0x08
};
struct Slot_140AC5200
{
    char pad00[0x20];
    unsigned long long nShift;              // 0x20
    char pad28[8];
    unsigned long long nMask;               // 0x30
    char pad38[0x18];
};
struct Pool_140AC5200
{
    char pad00[0xC];
    bool bEnabled;                          // 0x0C
    char pad0D[3];
    unsigned long long nShift;              // 0x10
    unsigned long long nMask;               // 0x18
    char pad20[0x88];
    unsigned int nSlots;                    // 0xA8
    char padAC[4];
    Slot_140AC5200* pSlots;                 // 0xB0
    _RTL_SRWLOCK tLock;                     // 0xB8
    unsigned int* pBuckets;                 // 0xC0
    unsigned long long* pKeys;              // 0xC8
    unsigned int* pNext;                    // 0xD0
    char padD8[8];
    unsigned int nBuckets;                  // 0xE0
};
struct Owner_140AC5200
{
    char pad00[0xA8];
    Pool_140AC5200* pPool;                  // 0xA8

    bool sub_0000000140AC5200(Handle_140AC5200 tHandle);
};

inline unsigned long long Hash_140AC5200(unsigned long long nKey)
{
    unsigned long long nHash = nKey;
    nHash ^= nHash >> 33;
    nHash *= 0xff51afd7ed558ccdull;
    nHash ^= nHash >> 33;
    nHash *= 0xc4ceb9fe1a85ec53ull;
    nHash ^= nHash >> 33;
    return nHash;
}

inline int Status_140AC5200(Pool_140AC5200* pPool, Handle_140AC5200 tHandle)
{
    if (!pPool || !pPool->bEnabled)
        return 6;
    unsigned long long nId = _byteswap_uint64(tHandle.nId);
    unsigned long long nSlot = (nId >> pPool->nShift) & pPool->nMask;
    if (nSlot > 0xFFFFFFFF || nSlot >= pPool->nSlots)
        return 10;
    Slot_140AC5200* pSlot = &pPool->pSlots[(unsigned int)nSlot];
    unsigned long long nKey = (nId >> pSlot->nShift) & pSlot->nMask;
    AcquireSRWLockExclusive(&pPool->tLock);
    unsigned int nIndex;
    if (!pPool->pBuckets)
        nIndex = 0xFFFFFFFF;
    else
    {
        nIndex = pPool->pBuckets[(unsigned int)Hash_140AC5200(nKey) & (pPool->nBuckets - 1)];
        while (nIndex != 0xFFFFFFFF && pPool->pKeys[nIndex] != nKey)
            nIndex = pPool->pNext[nIndex];
    }
    ReleaseSRWLockExclusive(&pPool->tLock);
    return nIndex != 0xFFFFFFFF ? 0 : 3;
}

// 0x0000000140AC5200
bool Owner_140AC5200::sub_0000000140AC5200(Handle_140AC5200 tHandle)
{
    return Status_140AC5200(pPool, tHandle) == 0;
}
