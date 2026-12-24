struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C16530
{
    void sub_0000000140C16530();   // 0x0000000140C16530
    unsigned char aUnknown00[0x1B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_140064390;
struct Owner_140064390;
Slot_140064390* sub_0000000140064390(Owner_140064390* pOwner);   // 0x0000000140064390
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C10BB0
void sub_0000000140C10BB0(Ring_140C16530* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(((void*)sub_0000000140064390((Owner_140064390*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C16530();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
