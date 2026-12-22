struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Guard_140A35E20
{
    _RTL_SRWLOCK& tLock;
    Guard_140A35E20(_RTL_SRWLOCK& t) : tLock(t) { AcquireSRWLockExclusive((&tLock)); }
    ~Guard_140A35E20() { ReleaseSRWLockExclusive((&tLock)); }
};
struct ID3D12Fence;
struct ID3D12CommandQueue
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual long Signal(ID3D12Fence* pFence, unsigned long long nValue);
    virtual long Wait(ID3D12Fence* pFence, unsigned long long nValue);
};

struct Submitter_0000000140A360E0
{
    char unk0x00[0x20];
    char* pDevice;   // 0x20
    _RTL_SRWLOCK tLock;   // 0x28
    ID3D12CommandQueue* pCommandQueue;   // 0x30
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

struct FenceRef_0000000140A35E20
{
    void* p00;
    ID3D12Fence* pFence;   // 0x08
};

void sub_0000000140A360E0(Submitter_0000000140A360E0* pThis);   // 0x0000000140A360E0

// Under the lock, submits what is recorded and makes the queue wait for the fence value.
// 0x0000000140A35E20
void sub_0000000140A35E20(Submitter_0000000140A360E0* pThis, FenceRef_0000000140A35E20* pFence, unsigned long long nValue)
{
    Guard_140A35E20 tGuard(pThis->tLock);
    if (pThis->nError >= 0)
    {
        sub_0000000140A360E0(pThis);
        int nResult = pThis->pCommandQueue->Wait(pFence->pFence, nValue);
        if (nResult < 0)
        {
            pThis->nError = nResult;
            pThis->szFailedCall = "Wait";
        }
    }
}
