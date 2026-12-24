struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Message_1406C66E0;
struct sub_00000001406CF9D0_Msg;

Message_1406C66E0* sub_000000014011F4F0();                          // 0x000000014011F4F0
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pPart);                              // 0x0000000140C1A2C0
sub_00000001406CF9D0_Msg* sub_00000001406C66E0(Message_1406C66E0* pThis);   // 0x00000001406C66E0
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

struct Ring_140C13830
{
    void sub_0000000140C13830();   // 0x0000000140C13830
    char aPad000[0x170];
    _RTL_SRWLOCK lock;      // 0x170
    bool bDirty;            // 0x178
};


// Refreshes both parts of the current context, then rebuilds the manager under its lock and clears its flag.
// 0x0000000140C0D6D0
void sub_0000000140C0D6D0(Ring_140C13830* pManager)
{
    Message_1406C66E0* pContext = sub_000000014011F4F0();
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)pContext)));
    sub_0000000140C1B860((void*)(sub_00000001406C66E0(pContext)));
    AcquireSRWLockExclusive(&pManager->lock);
    pManager->sub_0000000140C13830();
    pManager->bDirty = false;
    ReleaseSRWLockExclusive(&pManager->lock);
}
