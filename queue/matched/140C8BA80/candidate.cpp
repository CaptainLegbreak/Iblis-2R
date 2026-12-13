struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Settings_140C84E60;

struct Entry_140C8BA80
{
    unsigned char aUnknown00[0xB0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

Settings_140C84E60* sub_00000001404E91A0(void* pEntry);   // 0x00000001404E91A0
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C913C0(Entry_140C8BA80* pEntry);   // 0x0000000140C913C0

// 0x0000000140C8BA80
void sub_0000000140C8BA80(Entry_140C8BA80* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140718AE0(sub_00000001404E91A0(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C913C0(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
