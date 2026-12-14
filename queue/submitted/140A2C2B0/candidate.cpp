// pm_dx12::BundleCmdList::CloseBundle: closes the D3D12 command list and turns a failure into an error result.
struct ErrorInfo_0000000140A2C2B0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_0000000140A2C2B0() : nKind(0), nFlag(0), nValue(0) {}
};

struct CommandList_0000000140A2C2B0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08();
    virtual int Close();   // 0x48
};

struct Device_0000000140A2C2B0
{
    ErrorInfo_0000000140A2C2B0 sub_0000000140A222E0(int hr);   // 0x0000000140A222E0
};

struct BundleCmdList_0000000140A2C2B0
{
    unsigned char pad00[0x28];
    Device_0000000140A2C2B0* pDevice;           // 0x28
    CommandList_0000000140A2C2B0* pCommandList; // 0x30
    unsigned char pad38[0x50 - 0x38];
    bool bOpen;                                 // 0x50

    ErrorInfo_0000000140A2C2B0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2C2B0 tInfo, const char* szWhat);   // 0x0000000140A15620
    ErrorInfo_0000000140A2C2B0 CloseBundle();
};

struct BundleBase_0000000140A2C2B0
{
    unsigned char pad00[0x30];
    bool bOpen;   // 0x30 (0x50 in the full object)
    ErrorInfo_0000000140A2C2B0 CloseBundle();
};

// 0x0000000140A2C2B0
ErrorInfo_0000000140A2C2B0 BundleBase_0000000140A2C2B0::CloseBundle()
{
    bOpen = false;
    BundleCmdList_0000000140A2C2B0* pThis = (BundleCmdList_0000000140A2C2B0*)((char*)this - 0x20);
    int hr = pThis->pCommandList->Close();
    if (hr < 0)
    {
        ErrorInfo_0000000140A2C2B0 tInfo = pThis->pDevice->sub_0000000140A222E0(hr);
        return pThis->sub_0000000140A15620(2, "pm_dx12::BundleCmdList::CloseBundle", tInfo, "Close Failed");
    }
    return ErrorInfo_0000000140A2C2B0();
}
