struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Request_1409E08D0
{
    char _unk00[0x38];
    void* pContext;         // 0x38
    char tKey[0x28];        // 0x40
    char tValue[0x10];      // 0x68
};

struct Device_1409E08D0;

struct Owner_1409E08D0
{
    char _unk00[0x38];
    int nId;                    // 0x38
    Device_1409E08D0* pDevice;  // 0x40
};

struct Device_1409E08D0
{
    char _unk000[0x30];
    _RTL_SRWLOCK tLock;         // 0x30
    char _unk038[0x4a0];
    bool bDeferred;             // 0x4d8
};

void sub_00000001409D3B50(Device_1409E08D0* pDevice, int nId, Owner_1409E08D0* pOwner, void* pKey, void* pValue, void* pContext);   // 0x00000001409D3B50
void sub_00000001409E0960(Owner_1409E08D0* pThis, void* pKey, void* pContext);   // 0x00000001409E0960

// 0x00000001409E08D0
void sub_00000001409E08D0(Owner_1409E08D0* pThis, Request_1409E08D0* pRequest)
{
    Device_1409E08D0* pDevice = pThis->pDevice;
    if (pDevice->bDeferred)
    {
        sub_00000001409D3B50(pDevice, pThis->nId, pThis, pRequest->tKey, pRequest->tValue, pRequest->pContext);
        return;
    }
    AcquireSRWLockExclusive(&pDevice->tLock);
    sub_00000001409E0960(pThis, pRequest->tKey, pRequest->pContext);
    ReleaseSRWLockExclusive(&pDevice->tLock);
}
