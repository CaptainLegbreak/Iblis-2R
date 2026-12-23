struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C8D6A0
{
    void sub_0000000140C8D6A0();   // 0x0000000140C8D6A0
    unsigned char aUnknown00[0x2B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Entry;
struct Owner;
Entry* sub_00000001400696D0(Owner*self);   // 0x00000001400696D0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C87130
void sub_0000000140C87130(Ring_140C8D6A0* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(((void*)sub_00000001400696D0((Owner*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C8D6A0();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
