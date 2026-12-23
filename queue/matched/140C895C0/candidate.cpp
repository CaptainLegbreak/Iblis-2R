struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Message_1404E5770;
struct sub_000000014073F6D0_Msg;

Message_1404E5770* sub_0000000140182FA0();                          // 0x0000000140182FA0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pPart);                              // 0x0000000140C95BF0
sub_000000014073F6D0_Msg* sub_00000001404E5770(Message_1404E5770* pThis);   // 0x00000001404E5770
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170

struct Ring_140C8F7F0
{
    void sub_0000000140C8F7F0();   // 0x0000000140C8F7F0
    char aPad000[0x270];
    _RTL_SRWLOCK lock;      // 0x270
    bool bDirty;            // 0x278
};


// Refreshes both parts of the current context, then rebuilds the manager under its lock and clears its flag.
// 0x0000000140C895C0
void sub_0000000140C895C0(Ring_140C8F7F0* pManager)
{
    Message_1404E5770* pContext = sub_0000000140182FA0();
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)pContext)));
    sub_0000000140C97170((void*)(sub_00000001404E5770(pContext)));
    AcquireSRWLockExclusive(&pManager->lock);
    pManager->sub_0000000140C8F7F0();
    pManager->bDirty = false;
    ReleaseSRWLockExclusive(&pManager->lock);
}
