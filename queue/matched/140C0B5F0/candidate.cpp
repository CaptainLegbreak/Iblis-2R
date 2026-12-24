struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_00000001400640D0();   // 0x00000001400640D0
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

struct Owner_140C0B5F0
{
    char pad000[0x260];
    _RTL_SRWLOCK tLock;   // +0x260
    bool bPending;

    void sub_0000000140C11B40();   // 0x0000000140C11B40
    void Flush();
};

// 0x0000000140C0B5F0
void Owner_140C0B5F0::Flush()
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(sub_00000001400640D0()))));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C11B40();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
