struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Entry_140C87130
{
    unsigned char aUnknown00[0x2B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_00000001400696D0(void* pEntry);   // 0x00000001400696D0
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C8D6A0(Entry_140C87130* pEntry);   // 0x0000000140C8D6A0

// 0x0000000140C87130
void sub_0000000140C87130(Entry_140C87130* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_00000001400696D0(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C8D6A0(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
