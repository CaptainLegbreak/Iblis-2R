struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Request_140A535C0
{
    char _unk00[0x38];
    void* pContext;         // 0x38
    char tKey[0x28];        // 0x40
    char tValue[0x10];      // 0x68
};

struct Device_140A535C0;

struct Owner_140A535C0
{
    char _unk00[0x38];
    int nId;                    // 0x38
    Device_140A535C0* pDevice;  // 0x40
};

struct Device_140A535C0
{
    char _unk000[0x30];
    _RTL_SRWLOCK tLock;         // 0x30
    char _unk038[0x4a0];
    bool bDeferred;             // 0x4d8
};

void sub_0000000140A46840(Device_140A535C0* pDevice, int nId, Owner_140A535C0* pOwner, void* pKey, void* pValue, void* pContext);   // 0x0000000140A46840
void sub_0000000140A53650(Owner_140A535C0* pThis, void* pKey, void* pContext);   // 0x0000000140A53650

// 0x0000000140A535C0
void sub_0000000140A535C0(Owner_140A535C0* pThis, Request_140A535C0* pRequest)
{
    Device_140A535C0* pDevice = pThis->pDevice;
    if (pDevice->bDeferred)
    {
        sub_0000000140A46840(pDevice, pThis->nId, pThis, pRequest->tKey, pRequest->tValue, pRequest->pContext);
        return;
    }
    AcquireSRWLockExclusive(&pDevice->tLock);
    sub_0000000140A53650(pThis, pRequest->tKey, pRequest->pContext);
    ReleaseSRWLockExclusive(&pDevice->tLock);
}
