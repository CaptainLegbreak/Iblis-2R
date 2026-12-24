// pm_dx12::CmdQueueImpl<pm_dx12::CopyCmdQueueTraits>::FinishInternal: returns the queue's pending error if there is
// one; otherwise signals the fence with the next value, waits for it on the queue's event and lets the device retire
// the work up to that value. A failed Signal or SetEventOnCompletion is reported through the error helper.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct ErrorInfo_00000001409BE600
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Retirer_1409C39C0
{
    void sub_00000001409AE450(void* pQueue, unsigned long long nValue);   // 0x00000001409AE450
};

struct Device_00000001409BE600
{
    ErrorInfo_00000001409BE600 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
    char pad[0x4D0];
    Retirer_1409C39C0 tRetirer;             // 0x4D0
};

struct ID3D12Fence_1409C39C0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40();
    virtual int SetEventOnCompletion(unsigned long long nValue, void* hEvent);   // 0x48
};

struct ID3D12CommandQueue_1409C39C0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68();
    virtual int Signal(ID3D12Fence_1409C39C0* pFence, unsigned long long nValue);   // 0x70
};

struct CmdQueueImpl_1409C39C0
{
    char pad00[0x20];
    Device_00000001409BE600* pDevice;       // 0x20
    char pad28[8];
    ID3D12CommandQueue_1409C39C0* pQueue;   // 0x30
    char pad38[8];
    ID3D12Fence_1409C39C0* pFence;          // 0x40
    void* hEvent;                           // 0x48
    unsigned long long nFenceValue;         // 0x50

    ErrorInfo_00000001409BE600 FlushInternal();   // 0x00000001409C3800
    ErrorInfo_00000001409BE600 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BE600 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409BE600 sub_00000001409C39C0();
};

// 0x00000001409C39C0
ErrorInfo_00000001409BE600 CmdQueueImpl_1409C39C0::sub_00000001409C39C0()
{
    {
        ErrorInfo_00000001409BE600 tPending = FlushInternal();
        if (tPending.nKind)
            return tPending;
    }
    ++nFenceValue;
    const unsigned long long nValue = nFenceValue;
    int hResult = pQueue->Signal(pFence, nValue);
    if (hResult < 0)
    {
        ErrorInfo_00000001409BE600 tError = pDevice->sub_00000001409AF6D0(hResult);
        return sub_00000001409A2A10(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FinishInternal", tError,
                                    "Signal Failed");
    }
    hResult = pFence->SetEventOnCompletion(nValue, hEvent);
    if (hResult < 0)
    {
        ErrorInfo_00000001409BE600 tError = pDevice->sub_00000001409AF6D0(hResult);
        return sub_00000001409A2A10(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FinishInternal", tError,
                                    "SetEventOnCompletion Failed");
    }
    WaitForSingleObjectEx(hEvent, 0xFFFFFFFF, 0);
    pDevice->tRetirer.sub_00000001409AE450(this, nValue);
    return { 0, 0, 0 };
}
