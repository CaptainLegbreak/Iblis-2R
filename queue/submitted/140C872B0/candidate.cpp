struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Entry_140C872B0
{
    unsigned char aUnknown00[0x260];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_0000000140069780(void* pEntry);   // 0x0000000140069780
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C8D8D0(Entry_140C872B0* pEntry);   // 0x0000000140C8D8D0

// 0x0000000140C872B0
void sub_0000000140C872B0(Entry_140C872B0* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_0000000140069780(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C8D8D0(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
