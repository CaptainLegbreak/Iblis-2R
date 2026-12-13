// Pushes the current settings into two subsystems, then under the object's lock refreshes it and clears its pending
// flag.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Object_140C891A0
{
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;          // 0x70
    bool bPending;               // 0x78
};

void* sub_0000000140182E50();   // 0x0000000140182E50
void* sub_0000000140718AE0(void* pSettings);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void* sub_00000001404E5770(void* pSettings);   // 0x00000001404E5770
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170
void sub_0000000140C8F380(Object_140C891A0* pThis);   // 0x0000000140C8F380

// 0x0000000140C891A0
void sub_0000000140C891A0(Object_140C891A0* pThis)
{
    void* pSettings = sub_0000000140182E50();
    sub_0000000140C95BF0(sub_0000000140718AE0(pSettings));
    sub_0000000140C97170(sub_00000001404E5770(pSettings));
    AcquireSRWLockExclusive(&pThis->tLock);
    sub_0000000140C8F380(pThis);
    pThis->bPending = false;
    ReleaseSRWLockExclusive(&pThis->tLock);
}
