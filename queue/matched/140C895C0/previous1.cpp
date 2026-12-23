struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Context_140C895C0;
struct PartB_140C895C0;

Context_140C895C0* sub_0000000140182FA0();                          // 0x0000000140182FA0
void* sub_0000000140718AE0(void* pContext);                         // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pPart);                              // 0x0000000140C95BF0
PartB_140C895C0* sub_00000001404E5770(Context_140C895C0* pContext);  // 0x00000001404E5770
void sub_0000000140C97170(PartB_140C895C0* pPart);                   // 0x0000000140C97170

struct Manager_140C895C0
{
    char aPad000[0x270];
    _RTL_SRWLOCK lock;      // 0x270
    bool bDirty;            // 0x278
};

void sub_0000000140C8F7F0(Manager_140C895C0* pManager);   // 0x0000000140C8F7F0

// Refreshes both parts of the current context, then rebuilds the manager under its lock and clears its flag.
// 0x0000000140C895C0
void sub_0000000140C895C0(Manager_140C895C0* pManager)
{
    Context_140C895C0* pContext = sub_0000000140182FA0();
    sub_0000000140C95BF0(sub_0000000140718AE0(pContext));
    sub_0000000140C97170(sub_00000001404E5770(pContext));
    AcquireSRWLockExclusive(&pManager->lock);
    sub_0000000140C8F7F0(pManager);
    pManager->bDirty = false;
    ReleaseSRWLockExclusive(&pManager->lock);
}
