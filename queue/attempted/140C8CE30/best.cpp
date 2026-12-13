// Whether the current entry is in state 2, read under the owner's lock; the entry table is created on first use.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Entry_140C8CE30
{
    char unk0x00[0x80];
    int nState;   // 0x80
    char unk0x64[0x4];
};
struct Owner_140C8CE30
{
    char unk0x00[0x08];
    Entry_140C8CE30* pBegin;   // 0x08
    Entry_140C8CE30* pEnd;   // 0x10
    char unk0x18[0x70];
    unsigned long long nCurrent;   // 0xA8
    char unk0x90[0x08];
    _RTL_SRWLOCK tLock;   // 0xB8
};
void sub_000000014006B040(void* pTable, unsigned long long nCount);   // 0x000000014006B040

// 0x0000000140C8CE30
bool sub_0000000140C8CE30(Owner_140C8CE30* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->pEnd)
        sub_000000014006B040(&pThis->pBegin, 1);
    bool bResult = pThis->pBegin[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
