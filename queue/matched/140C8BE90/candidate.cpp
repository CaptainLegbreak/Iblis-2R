struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C91830
{
    void sub_0000000140C91830();   // 0x0000000140C91830
    unsigned char aUnknown00[0xA0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Slot_1404E9250;
struct Owner_1404E9250;
Slot_1404E9250* sub_00000001404E9250(Owner_1404E9250* self);   // 0x00000001404E9250
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8BE90
void sub_0000000140C8BE90(Ring_140C91830* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(((void*)sub_00000001404E9250((Owner_1404E9250*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C91830();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
