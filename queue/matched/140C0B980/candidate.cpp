struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C11FA0
{
    void sub_0000000140C11FA0();   // 0x0000000140C11FA0
    unsigned char aUnknown00[0x260];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_140C0BAA0;
struct Owner_140064230;
Slot_140C0BAA0* sub_0000000140064230(Owner_140064230* self);   // 0x0000000140064230
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C0B980
void sub_0000000140C0B980(Ring_140C11FA0* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(((void*)sub_0000000140064230((Owner_140064230*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C11FA0();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
