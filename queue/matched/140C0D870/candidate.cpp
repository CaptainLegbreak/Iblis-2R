// Pushes the current settings into two subsystems, then under the object's lock refreshes it and clears its pending
// flag.
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Ring_140C13A50
{
    void Advance();   // 0x0000000140C13A50
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;          // 0x70
    bool bPending;               // 0x78
};

void* sub_000000014014E4F0();   // 0x000000014014E4F0
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
struct sub_00000001406CF9D0_Msg;
struct Message_140499030;
sub_00000001406CF9D0_Msg* sub_0000000140499030(Message_140499030* pThis);   // 0x0000000140499030
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

// 0x0000000140C0D870
void sub_0000000140C0D870(Ring_140C13A50* pThis)
{
    void* pSettings = sub_000000014014E4F0();
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)pSettings)));
    sub_0000000140C1B860(((void*)sub_0000000140499030((Message_140499030*)pSettings)));
    AcquireSRWLockExclusive(&pThis->tLock);
    pThis->Advance();
    pThis->bPending = false;
    ReleaseSRWLockExclusive(&pThis->tLock);
}
