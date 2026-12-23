struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140069570();   // 0x0000000140069570
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

struct Owner_140C86D10
{
    char pad000[0x300];
    _RTL_SRWLOCK tLock;   // +0x300
    bool bPending;

    void sub_0000000140C8D220();   // 0x0000000140C8D220
    void Flush();
};

// 0x0000000140C86D10
void Owner_140C86D10::Flush()
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(sub_0000000140069570()))));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C8D220();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
