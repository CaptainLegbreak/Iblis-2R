// Whether the current entry is in state 2, read under the owner's lock; the entry table is created on first use.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C8A3A0
{
    char unk0x00[0x68];
    int nState;   // 0x68
    char unk0x6C[0x4];
};
struct Owner_140C8A3A0
{
    char unk0x00[0x08];
    Entry_140C8A3A0* pBegin;   // 0x08
    Entry_140C8A3A0* pEnd;   // 0x10
    char unk0x18[0x78];
    unsigned long long nCurrent;   // 0x90
    char unk0x98[0x08];
    _RTL_SRWLOCK tLock;   // 0xA0
};
struct MessageVector_1400F8B60
{
    void Resize(unsigned long long nNewSize);   // 0x00000001400F8B60
};

// 0x0000000140C8A3A0
bool sub_0000000140C8A3A0(Owner_140C8A3A0* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->pEnd)
        ((MessageVector_1400F8B60*)(&pThis->pBegin))->Resize(1);
    bool bResult = pThis->pBegin[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
