struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_0000000140104710();   // 0x0000000140104710
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
struct sub_000000014073F6D0_Msg;
struct Message_140731890;
sub_000000014073F6D0_Msg* sub_0000000140731890(Message_140731890* pThis);   // 0x0000000140731890
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170

struct Owner_140C87B20
{
    char pad000[0x230];
    _RTL_SRWLOCK tLock;   // +0x230
    bool bPending;

    void sub_0000000140C8DD30();   // 0x0000000140C8DD30
    void Flush();
};

// 0x0000000140C87B20
void Owner_140C87B20::Flush()
{
    void* pSettings = sub_0000000140104710();
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)pSettings)));
    sub_0000000140C97170(((void*)sub_0000000140731890((Message_140731890*)pSettings)));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C8DD30();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
