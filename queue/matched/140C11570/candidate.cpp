struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140620400();   // 0x0000000140620400
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
struct sub_00000001406CF9D0_Msg;
struct Message_140499030;
sub_00000001406CF9D0_Msg* sub_0000000140499030(Message_140499030* pThis);   // 0x0000000140499030
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

struct Owner_140C11570
{
    char pad000[0x1F0];
    _RTL_SRWLOCK tLock;   // +0x1F0
    bool bPending;

    void sub_0000000140C16E10();   // 0x0000000140C16E10
    void Flush();
};

// 0x0000000140C11570
void Owner_140C11570::Flush()
{
    void* pSettings = sub_0000000140620400();
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)pSettings)));
    sub_0000000140C1B860(((void*)sub_0000000140499030((Message_140499030*)pSettings)));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C16E10();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
