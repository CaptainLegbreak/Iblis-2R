// pm_dx12::CopyCmdListImpl<pm_dx12::BundleCmdListTraits>::End: unlinks the bundle from its pending list if it is on
// one, then closes the command list; a failed Close is reported through the owner's error helper.
struct ErrorInfo_0000000140A334E0
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Device_0000000140A334E0
{
    ErrorInfo_0000000140A334E0 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
};

struct ID3D12GraphicsCommandList_0000000140A334E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual int Close();                    // 0x48
};

struct Owner_0000000140A334E0
{
    ErrorInfo_0000000140A334E0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A334E0 tInfo, const char* szWhat);   // 0x0000000140A15620
};

void sub_0000000140A1EBD0(void* pState);   // 0x0000000140A1EBD0
void sub_0000000140A38BA0(void* pLink);   // 0x0000000140A38BA0

struct CopyCmdListImpl_0000000140A334E0
{
    void* pVtbl;                                        // 0x00
    Device_0000000140A334E0* pDevice;                   // 0x08
    ID3D12GraphicsCommandList_0000000140A334E0* pList;  // 0x10
    char pad0x18[0x08];
    void* pPending;                                     // 0x20
    char pad0x28[0x08];
    bool bRecording;                                    // 0x30
    void* pState;                                       // 0x38

    ErrorInfo_0000000140A334E0 End();
};

// 0x0000000140A334E0
ErrorInfo_0000000140A334E0 CopyCmdListImpl_0000000140A334E0::End()
{
    Owner_0000000140A334E0* pOwner = reinterpret_cast<Owner_0000000140A334E0*>(reinterpret_cast<char*>(this) - 0x20);
    if (pPending)
        sub_0000000140A38BA0(pOwner);
    bRecording = false;
    sub_0000000140A1EBD0(pState);
    int hResult = pList->Close();
    if (hResult < 0)
    {
        ErrorInfo_0000000140A334E0 tError = pDevice->sub_0000000140A222E0(hResult);
        ErrorInfo_0000000140A334E0 tResult = pOwner->sub_0000000140A15620(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::BundleCmdListTraits>::End",
                                                                          tError, "Close Failed");
        if (tResult.nKind)
            return tResult;
    }
    return { 0, 0, 0 };
}
