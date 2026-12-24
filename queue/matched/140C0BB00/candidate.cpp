struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C121D0
{
    void sub_0000000140C121D0();   // 0x0000000140C121D0
    unsigned char aUnknown00[0x2B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Entry;
struct Owner;
Entry* sub_00000001400642E0(Owner*self);   // 0x00000001400642E0
struct Message_1406A2190;
struct Owner_1406A2190;
Message_1406A2190* sub_00000001406A2190(Owner_1406A2190* pThis);   // 0x00000001406A2190
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C0BB00
void sub_0000000140C0BB00(Ring_140C121D0* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A2190((Owner_1406A2190*)(((void*)sub_00000001400642E0((Owner*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C121D0();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
