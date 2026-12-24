struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_00000001400E8060();   // 0x00000001400E8060
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0
struct sub_00000001406CF9D0_Msg;
struct Message_1406C1B90;
sub_00000001406CF9D0_Msg* sub_00000001406C1B90(Message_1406C1B90* pThis);   // 0x00000001406C1B90
void sub_0000000140C1B860(void* pState);   // 0x0000000140C1B860

struct Owner_140C0C1F0
{
    char pad000[0x230];
    _RTL_SRWLOCK tLock;   // +0x230
    bool bPending;

    void sub_0000000140C12400();   // 0x0000000140C12400
    void Flush();
};

// 0x0000000140C0C1F0
void Owner_140C0C1F0::Flush()
{
    void* pSettings = sub_00000001400E8060();
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)pSettings)));
    sub_0000000140C1B860(((void*)sub_00000001406C1B90((Message_1406C1B90*)pSettings)));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C12400();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
