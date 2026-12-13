struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Context_140C89000;
struct PartB_140C89000;

Context_140C89000* sub_00000001401448F0();                          // 0x00000001401448F0
void* sub_0000000140718AE0(void* pContext);                         // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pPart);                              // 0x0000000140C95BF0
PartB_140C89000* sub_00000001407363E0(Context_140C89000* pContext);  // 0x00000001407363E0
void sub_0000000140C97170(PartB_140C89000* pPart);                   // 0x0000000140C97170

struct Manager_140C89000
{
    char aPad000[0x170];
    _RTL_SRWLOCK lock;      // 0x170
    bool bDirty;            // 0x178
};

void sub_0000000140C8F160(Manager_140C89000* pManager);   // 0x0000000140C8F160

// Refreshes both parts of the current context, then rebuilds the manager under its lock and clears its flag.
// 0x0000000140C89000
void sub_0000000140C89000(Manager_140C89000* pManager)
{
    Context_140C89000* pContext = sub_00000001401448F0();
    sub_0000000140C95BF0(sub_0000000140718AE0(pContext));
    sub_0000000140C97170(sub_00000001407363E0(pContext));
    AcquireSRWLockExclusive(&pManager->lock);
    sub_0000000140C8F160(pManager);
    pManager->bDirty = false;
    ReleaseSRWLockExclusive(&pManager->lock);
}
