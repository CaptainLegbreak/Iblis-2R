// Pushes the current settings into two subsystems, then under the object's lock refreshes it and clears its pending
// flag.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Ring_140C8F380
{
    void Advance();   // 0x0000000140C8F380
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;          // 0x70
    bool bPending;               // 0x78
};

void* sub_0000000140182E50();   // 0x0000000140182E50
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
struct sub_000000014073F6D0_Msg;
struct Message_1404E5770;
sub_000000014073F6D0_Msg* sub_00000001404E5770(Message_1404E5770* pThis);   // 0x00000001404E5770
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170

// 0x0000000140C891A0
void sub_0000000140C891A0(Ring_140C8F380* pThis)
{
    void* pSettings = sub_0000000140182E50();
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)pSettings)));
    sub_0000000140C97170(((void*)sub_00000001404E5770((Message_1404E5770*)pSettings)));
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->Advance();
    pThis->bPending = false;
    ReleaseSRWLockExclusive(&pThis->tLock);
}
