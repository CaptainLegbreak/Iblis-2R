// pm_dx12::BundleCmdList::CloseBundle: closes the D3D12 command list and turns a failure into an error result.
struct ErrorInfo_00000001409B96A0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_00000001409B96A0() : nKind(0), nFlag(0), nValue(0) {}
};

struct CommandList_00000001409B96A0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual int Close();   // 0x48
};

struct Device_00000001409B96A0
{
    ErrorInfo_00000001409B96A0 sub_00000001409AF6D0(int hr);   // 0x00000001409AF6D0
};

struct BundleCmdList_00000001409B96A0
{
    unsigned char pad00[0x28];
    Device_00000001409B96A0* pDevice;           // 0x28
    CommandList_00000001409B96A0* pCommandList; // 0x30
    unsigned char pad38[0x50 - 0x38];
    bool bOpen;                                 // 0x50

    ErrorInfo_00000001409B96A0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409B96A0 tInfo, const char* szWhat);   // 0x00000001409A2A10
    ErrorInfo_00000001409B96A0 CloseBundle();
};

struct BundleBase_00000001409B96A0
{
    unsigned char pad00[0x30];
    bool bOpen;   // 0x30 (0x50 in the full object)
    ErrorInfo_00000001409B96A0 CloseBundle();
};

// 0x00000001409B96A0
ErrorInfo_00000001409B96A0 BundleBase_00000001409B96A0::CloseBundle()
{
    bOpen = false;
    BundleCmdList_00000001409B96A0* pThis = (BundleCmdList_00000001409B96A0*)((char*)this - 0x20);
    int hr = pThis->pCommandList->Close();
    if (hr < 0)
    {
        ErrorInfo_00000001409B96A0 tInfo = pThis->pDevice->sub_00000001409AF6D0(hr);
        return pThis->sub_00000001409A2A10(2, "pm_dx12::BundleCmdList::CloseBundle", tInfo, "Close Failed");
    }
    return ErrorInfo_00000001409B96A0();
}
