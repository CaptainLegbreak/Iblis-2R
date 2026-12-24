struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C16140
{
    void Advance();   // 0x0000000140C16140
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct sub_0000000140C8C110Entry;
struct Pool_1405E7A60;
sub_0000000140C8C110Entry* sub_00000001405E7A60(Pool_1405E7A60* p);   // 0x00000001405E7A60
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C106E0
void sub_0000000140C106E0(Ring_140C16140* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(((void*)sub_00000001405E7A60((Pool_1405E7A60*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->Advance();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
