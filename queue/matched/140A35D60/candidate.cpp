struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);
struct Submitter_0000000140A360E0
{
    char unk0x00[0x20];
    char* pDevice;   // 0x20
    char unk0x28[0x08];
    void* pCommandQueue;   // 0x30
    char unk0x38[0x20];
    void* pLists;   // 0x58
    unsigned long long nCount;   // 0x60
    char unk0x68[0x08];
    void* pFence;   // 0x70
    unsigned long long nPending;   // 0x78
    char unk0x80[0x28];
    int nError;   // 0xA8
    char unk0xAC[0x04];
    const char* szFailedCall;   // 0xB0
};
void sub_0000000140A360E0(Submitter_0000000140A360E0* pThis);   // 0x0000000140A360E0
struct CommandQueue_140A35D60
{
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6();
    virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12(); virtual void S13();
    virtual int Signal(void* pFence, unsigned long long nValue);
};
struct FenceHolder_140A35D60 { void* pUnk00; void* pFence; };
struct Guard_140A35D60
{
    _RTL_SRWLOCK& tLock;
    Guard_140A35D60(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive(&tLock); }
    ~Guard_140A35D60() { ReleaseSRWLockExclusive(&tLock); }
};

// 0x0000000140A35D60
void sub_0000000140A35D60(Submitter_0000000140A360E0* pThis, FenceHolder_140A35D60* pHolder, unsigned long long nValue)
{
    Guard_140A35D60 tGuard(*((_RTL_SRWLOCK*)pThis->unk0x28));
    if (pThis->nError >= 0)
    {
        sub_0000000140A360E0(pThis);
        int nResult = ((CommandQueue_140A35D60*)pThis->pCommandQueue)->Signal(pHolder->pFence, nValue);
        if (nResult < 0)
        {
            pThis->nError = nResult;
            pThis->szFailedCall = "Signal";
        }
    }
}
