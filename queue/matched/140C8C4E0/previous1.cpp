struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Entry_140C8C4E0
{
    unsigned char aUnknown00[0x1B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_00000001400698E0(void* pEntry);   // 0x00000001400698E0
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C91E60(Entry_140C8C4E0* pEntry);   // 0x0000000140C91E60

// 0x0000000140C8C4E0
void sub_0000000140C8C4E0(Entry_140C8C4E0* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_00000001400698E0(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C91E60(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
