struct RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(RTL_SRWLOCK* SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(RTL_SRWLOCK* SRWLock);

struct sub_0000000140C866B0_Owner
{
    char pad00[0x70];
    RTL_SRWLOCK tLock;                      // 0x70
    char bDirty;                            // 0x78
};

void* sub_00000001406B8900(sub_0000000140C866B0_Owner* pOwner);   // 0x00000001406B8900
void* sub_0000000140747070(void* pObject);   // 0x0000000140747070
void* sub_0000000140747130(void* pObject);   // 0x0000000140747130
void sub_0000000140C95BF0(void* pState);   // 0x0000000140C95BF0
void sub_0000000140C96650(void* pState);   // 0x0000000140C96650
void sub_0000000140C8D030(sub_0000000140C866B0_Owner* pOwner);   // 0x0000000140C8D030

// 0x0000000140C866B0
void sub_0000000140C866B0(sub_0000000140C866B0_Owner* pOwner)
{
    void* pObject = sub_00000001406B8900(pOwner);
    sub_0000000140C95BF0(sub_0000000140747070(pObject));
    sub_0000000140C96650(sub_0000000140747130(pObject));
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_0000000140C8D030(pOwner);
    pOwner->bDirty = 0;
    ReleaseSRWLockExclusive(&pOwner->tLock);
}
