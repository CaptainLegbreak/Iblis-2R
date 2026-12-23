struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Entry;

struct Ring_140C913C0
{
    void sub_0000000140C913C0();   // 0x0000000140C913C0
    unsigned char aUnknown00[0xB0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Owner;
Entry* sub_00000001404E91A0(Owner*self);   // 0x00000001404E91A0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8BA80
void sub_0000000140C8BA80(Ring_140C913C0* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(sub_00000001404E91A0((Owner*)pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C913C0();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
