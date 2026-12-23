struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C91A70
{
    void Advance();   // 0x0000000140C91A70
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct sub_0000000140C8C110Entry;
struct Pool_1406573A0;
sub_0000000140C8C110Entry* sub_00000001406573A0(Pool_1406573A0* p);   // 0x00000001406573A0
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8C010
void sub_0000000140C8C010(Ring_140C91A70* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(((void*)sub_00000001406573A0((Pool_1406573A0*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->Advance();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
