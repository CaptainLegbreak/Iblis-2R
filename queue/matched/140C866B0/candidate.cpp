struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct Pool_1406B8900
{
    void sub_0000000140C8D030();   // 0x0000000140C8D030
    char pad00[0x70];
    RTL_SRWLOCK tLock;                      // 0x70
    char bDirty;                            // 0x78
};

struct sub_0000000140C867C0Entry;
sub_0000000140C867C0Entry* sub_00000001406B8900(Pool_1406B8900* p);   // 0x00000001406B8900
struct Message_140747070;
struct Owner_140747070;
Message_140747070* sub_0000000140747070(Owner_140747070* pThis);   // 0x0000000140747070
struct Message_140747130;
struct Owner_140747130;
Message_140747130* sub_0000000140747130(Owner_140747130* pThis);   // 0x0000000140747130
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650

// 0x0000000140C866B0
void sub_0000000140C866B0(Pool_1406B8900* pOwner)
{
    void* pObject = ((void*)sub_00000001406B8900(pOwner));
    sub_0000000140C95BF0(((void*)sub_0000000140747070((Owner_140747070*)pObject)));
    sub_0000000140C96650(((void*)sub_0000000140747130((Owner_140747130*)pObject)));
    AcquireSRWLockExclusive(&pOwner->tLock);
    pOwner->sub_0000000140C8D030();
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
