struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Entry;

struct Ring_140C15A90
{
    void sub_0000000140C15A90();   // 0x0000000140C15A90
    unsigned char aUnknown00[0xB0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Owner;
Entry* sub_000000014049C8C0(Owner*self);   // 0x000000014049C8C0
struct Message_1406A8DE0;
struct Owner_1406A8DE0;
Message_1406A8DE0* sub_00000001406A8DE0(Owner_1406A8DE0* pThis);   // 0x00000001406A8DE0
void sub_0000000140C1A2C0(void* pState);   // 0x0000000140C1A2C0

// 0x0000000140C10150
void sub_0000000140C10150(Ring_140C15A90* pEntry)
{
    sub_0000000140C1A2C0(((void*)sub_00000001406A8DE0((Owner_1406A8DE0*)(sub_000000014049C8C0((Owner*)pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C15A90();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
