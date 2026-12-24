struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140064020();   // 0x0000000140064020
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

struct Owner_140C0B3E0
{
    char pad000[0x300];
    _RTL_SRWLOCK tLock;   // +0x300
    bool bPending;

    void sub_0000000140C118F0();   // 0x0000000140C118F0
    void Flush();
};

// 0x0000000140C0B3E0
void Owner_140C0B3E0::Flush()
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(sub_0000000140064020()))));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C118F0();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
