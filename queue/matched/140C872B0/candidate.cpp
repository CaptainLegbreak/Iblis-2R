struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C8D8D0
{
    void sub_0000000140C8D8D0();   // 0x0000000140C8D8D0
    unsigned char aUnknown00[0x260];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_140C873D0;
struct Owner_140069780;
Slot_140C873D0* sub_0000000140069780(Owner_140069780* self);   // 0x0000000140069780
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C872B0
void sub_0000000140C872B0(Ring_140C8D8D0* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(((void*)sub_0000000140069780((Owner_140069780*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C8D8D0();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
