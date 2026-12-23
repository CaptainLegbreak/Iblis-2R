struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140069620();   // 0x0000000140069620
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

struct Owner_140C86F20
{
    char pad000[0x260];
    _RTL_SRWLOCK tLock;   // +0x260
    bool bPending;

    void sub_0000000140C8D470();   // 0x0000000140C8D470
    void Flush();
};

// 0x0000000140C86F20
void Owner_140C86F20::Flush()
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(sub_0000000140069620()))));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C8D470();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
