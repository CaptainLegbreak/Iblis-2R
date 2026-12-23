// Whether the current entry is in state 2, read under the owner's lock; the entry table is created on first use.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C8B4B0
{
    char unk0x00[0x60];
    int nState;   // 0x60
    char unk0x64[0x4];
};
struct Owner_140C8B4B0
{
    char unk0x00[0x08];
    Entry_140C8B4B0* pBegin;   // 0x08
    Entry_140C8B4B0* pEnd;   // 0x10
    char unk0x18[0x70];
    unsigned long long nCurrent;   // 0x88
    char unk0x90[0x08];
    _RTL_SRWLOCK tLock;   // 0x98
};
struct MessageVector_1400D4B00
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400D4B00
};

// 0x0000000140C8B4B0
bool sub_0000000140C8B4B0(Owner_140C8B4B0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->pEnd)
        ((MessageVector_1400D4B00*)(&pThis->pBegin))->Resize(1);
    bool bResult = pThis->pBegin[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
