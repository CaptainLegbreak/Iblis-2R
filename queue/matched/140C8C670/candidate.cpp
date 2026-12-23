struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C92090
{
    void sub_0000000140C92090();   // 0x0000000140C92090
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_000000014015C1C0(void* pEntry);   // 0x000000014015C1C0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8C670
void sub_0000000140C8C670(Ring_140C92090* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(sub_000000014015C1C0(pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C92090();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
