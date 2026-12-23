struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

void* sub_000000014068FF20();   // 0x000000014068FF20
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
struct sub_000000014073F6D0_Msg;
struct Message_1404E5770;
sub_000000014073F6D0_Msg* sub_00000001404E5770(Message_1404E5770* pThis);   // 0x00000001404E5770
void sub_0000000140C97170(void* pState);   // 0x0000000140C97170

struct Owner_140C8CEA0
{
    char pad000[0x1F0];
    _RTL_SRWLOCK tLock;   // +0x1F0
    bool bPending;

    void sub_0000000140C92740();   // 0x0000000140C92740
    void Flush();
};

// 0x0000000140C8CEA0
void Owner_140C8CEA0::Flush()
{
    void* pSettings = sub_000000014068FF20();
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)pSettings)));
    sub_0000000140C97170(((void*)sub_00000001404E5770((Message_1404E5770*)pSettings)));
    AcquireSRWLockExclusive(&tLock);
    sub_0000000140C92740();
    bPending = false;
    ReleaseSRWLockExclusive(&tLock);
}
