struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Settings_140C094F0;

struct Ring_140C15CE0
{
    void Advance();   // 0x0000000140C15CE0
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Object_140C10430;
Settings_140C094F0* sub_0000000140C10430(Object_140C10430* p);   // 0x0000000140C10430
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C102D0
void sub_0000000140C102D0(Ring_140C15CE0* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(sub_0000000140C10430((Object_140C10430*)pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->Advance();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
