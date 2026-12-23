struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Entry_140C8C670
{
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_000000014015C1C0(void* pEntry);   // 0x000000014015C1C0
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C92090(Entry_140C8C670* pEntry);   // 0x0000000140C92090

// 0x0000000140C8C670
void sub_0000000140C8C670(Entry_140C8C670* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_000000014015C1C0(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C92090(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
