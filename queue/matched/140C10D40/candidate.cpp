struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C16760
{
    void sub_0000000140C16760();   // 0x0000000140C16760
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

void* sub_00000001401311A0(void* pEntry);   // 0x00000001401311A0
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C10D40
void sub_0000000140C10D40(Ring_140C16760* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(sub_00000001401311A0(pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C16760();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
