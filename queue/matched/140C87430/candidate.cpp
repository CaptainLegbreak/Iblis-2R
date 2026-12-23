struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);


struct Ring_140C8DB00
{
    void sub_0000000140C8DB00();   // 0x0000000140C8DB00
    unsigned char aUnknown00[0x2B0];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Entry;
struct Owner;
Entry* sub_0000000140069830(Owner*self);   // 0x0000000140069830
struct Message_140711E90;
struct Owner_140711E90;
Message_140711E90* sub_0000000140711E90(Owner_140711E90* pThis);   // 0x0000000140711E90
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C87430
void sub_0000000140C87430(Ring_140C8DB00* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140711E90((Owner_140711E90*)(((void*)sub_0000000140069830((Owner*)pEntry))))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->sub_0000000140C8DB00();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
