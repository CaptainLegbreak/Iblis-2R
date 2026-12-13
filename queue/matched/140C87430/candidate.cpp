struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Entry_140C87430
{
    unsigned char aUnknown00[0x2B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_0000000140069830(void* pEntry);   // 0x0000000140069830
void* sub_0000000140711E90(void* pSettings);   // 0x0000000140711E90
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C8DB00(Entry_140C87430* pEntry);   // 0x0000000140C8DB00

// 0x0000000140C87430
void sub_0000000140C87430(Entry_140C87430* pEntry)
{
    sub_0000000140C95BF0(sub_0000000140711E90(sub_0000000140069830(pEntry)));
    AcquireSRWLockExclusive(&pEntry->tLock);
    sub_0000000140C8DB00(pEntry);
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
