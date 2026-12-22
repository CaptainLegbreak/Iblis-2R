// pm_dx12::CmdQueueImpl<pm_dx12::CopyCmdQueueTraits>::FinishInternal: returns the queue's pending error if there is
// one; otherwise signals the fence with the next value, waits for it on the queue's event and lets the device retire
// the work up to that value. A failed Signal or SetEventOnCompletion is reported through the error helper.
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Retirer_140A366B0
{
    void sub_0000000140A21060(void* pQueue, unsigned long long nValue);   // 0x0000000140A21060
};

struct Device_0000000140A31210
{
    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
    char pad[0x4D0];
    Retirer_140A366B0 tRetirer;             // 0x4D0
};

struct ID3D12Fence_140A366B0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40();
    virtual int SetEventOnCompletion(unsigned long long nValue, void* hEvent);   // 0x48
};

struct ID3D12CommandQueue_140A366B0
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68();
    virtual int Signal(ID3D12Fence_140A366B0* pFence, unsigned long long nValue);   // 0x70
};

struct CmdQueueImpl_140A366B0
{
    char pad00[0x20];
    Device_0000000140A31210* pDevice;       // 0x20
    char pad28[8];
    ID3D12CommandQueue_140A366B0* pQueue;   // 0x30
    char pad38[8];
    ID3D12Fence_140A366B0* pFence;          // 0x40
    void* hEvent;                           // 0x48
    unsigned long long nFenceValue;         // 0x50

    ErrorInfo_0000000140A31210 FlushInternal();   // 0x0000000140A364F0
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A31210 sub_0000000140A366B0();
};

// 0x0000000140A366B0
ErrorInfo_0000000140A31210 CmdQueueImpl_140A366B0::sub_0000000140A366B0()
{
    {
        ErrorInfo_0000000140A31210 tPending = FlushInternal();
        if (tPending.nKind)
            return tPending;
    }
    ++nFenceValue;
    const unsigned long long nValue = nFenceValue;
    int hResult = pQueue->Signal(pFence, nValue);
    if (hResult < 0)
    {
        ErrorInfo_0000000140A31210 tError = pDevice->sub_0000000140A222E0(hResult);
        return sub_0000000140A15620(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FinishInternal", tError,
                                    "Signal Failed");
    }
    hResult = pFence->SetEventOnCompletion(nValue, hEvent);
    if (hResult < 0)
    {
        ErrorInfo_0000000140A31210 tError = pDevice->sub_0000000140A222E0(hResult);
        return sub_0000000140A15620(2, "pm_dx12::CmdQueueImpl<struct pm_dx12::ComputeCmdQueueTraits>::FinishInternal", tError,
                                    "SetEventOnCompletion Failed");
    }
    WaitForSingleObjectEx(hEvent, 0xFFFFFFFF, 0);
    pDevice->tRetirer.sub_0000000140A21060(this, nValue);
    return { 0, 0, 0 };
}
