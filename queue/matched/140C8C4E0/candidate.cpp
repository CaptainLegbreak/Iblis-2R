struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C91E60
{
    void sub_0000000140C91E60();   // 0x0000000140C91E60
    unsigned char aUnknown00[0x1B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_1400698E0;
struct Owner_1400698E0;
Slot_1400698E0* sub_00000001400698E0(Owner_1400698E0* pOwner);   // 0x00000001400698E0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8C4E0
void sub_0000000140C8C4E0(Ring_140C91E60* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(((void*)sub_00000001400698E0((Owner_1400698E0*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C91E60();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
