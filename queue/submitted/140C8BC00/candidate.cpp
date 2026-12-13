struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Settings_140C84E20;

struct Entry_140C8BC00
{
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

Settings_140C84E20* sub_0000000140C8BD60(void* pEntry);   // 0x0000000140C8BD60
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C91610(Entry_140C8BC00* pEntry);   // 0x0000000140C91610

// 0x0000000140C8BC00
void sub_0000000140C8BC00(Entry_140C8BC00* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_0000000140C8BD60(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C91610(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
