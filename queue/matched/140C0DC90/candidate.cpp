struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Message_140499030;
struct sub_00000001406CF9D0_Msg;

Message_140499030* sub_000000014014E640();                          // 0x000000014014E640
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pPart);                              // 0x0000000140C1A2C0
sub_00000001406CF9D0_Msg* sub_0000000140499030(Message_140499030* pThis);   // 0x0000000140499030
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

struct Ring_140C13EC0
{
    void sub_0000000140C13EC0();   // 0x0000000140C13EC0
    char aPad000[0x270];
    _RTL_SRWLOCK lock;      // 0x270
    bool bDirty;            // 0x278
};


// Refreshes both parts of the current context, then rebuilds the manager under its lock and clears its flag.
// 0x0000000140C0DC90
void sub_0000000140C0DC90(Ring_140C13EC0* pManager)
{
    Message_140499030* pContext = sub_000000014014E640();
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)pContext)));
    sub_0000000140C1B860((void*)(sub_0000000140499030(pContext)));
    AcquireSRWLockExclusive(&pManager->lock);
    pManager->sub_0000000140C13EC0();
    pManager->bDirty = false;
    ReleaseSRWLockExclusive(&pManager->lock);
}
