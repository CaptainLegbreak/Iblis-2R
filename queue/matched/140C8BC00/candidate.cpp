struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Settings_140C84E20;

struct Ring_140C91610
{
    void Advance();   // 0x0000000140C91610
    unsigned char aUnknown00[0x70];
    _RTL_SRWLOCK tLock;
    bool bPending;
};

struct Object_140C8BD60;
Settings_140C84E20* sub_0000000140C8BD60(Object_140C8BD60* p);   // 0x0000000140C8BD60
struct Message_140718AE0;
struct Owner_140718AE0;
Message_140718AE0* sub_0000000140718AE0(Owner_140718AE0* pThis);   // 0x0000000140718AE0
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0

// 0x0000000140C8BC00
void sub_0000000140C8BC00(Ring_140C91610* pEntry)
{
    sub_0000000140C95BF0(((void*)sub_0000000140718AE0((Owner_140718AE0*)(sub_0000000140C8BD60((Object_140C8BD60*)pEntry)))));
    AcquireSRWLockExclusive(&pEntry->tLock);
    pEntry->Advance();
    pEntry->bPending = false;
    ReleaseSRWLockExclusive(&pEntry->tLock);
}
