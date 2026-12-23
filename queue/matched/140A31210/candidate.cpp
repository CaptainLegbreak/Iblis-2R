// pm_dx12::CopyCmdListImpl<pm_dx12::ComputeCmdListTraits>::End: closes the command list; a failed Close is reported
// through the owner's error helper.
struct ErrorInfo_0000000140A31210
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Device_0000000140A31210
{
    ErrorInfo_0000000140A31210 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
};

struct ID3D12GraphicsCommandList_0000000140A31210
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

struct Owner_0000000140A31210
{
    ErrorInfo_0000000140A31210 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A31210 tInfo, const char* szWhat);   // 0x0000000140A15620
};

struct Slot_140A1EBD0;
long sub_0000000140A1EBD0(Slot_140A1EBD0* pSlot);   // 0x0000000140A1EBD0

struct CopyCmdListImpl_0000000140A31210
{
    void* pVtbl;                                        // 0x00
    Device_0000000140A31210* pDevice;                   // 0x08
    ID3D12GraphicsCommandList_0000000140A31210* pList;  // 0x10
    char pad0x18[0x18];
    bool bRecording;                                    // 0x30
    void* pState;                                       // 0x38

    ErrorInfo_0000000140A31210 End();
};

// 0x0000000140A31210
ErrorInfo_0000000140A31210 CopyCmdListImpl_0000000140A31210::End()
{
    bRecording = false;
    sub_0000000140A1EBD0((Slot_140A1EBD0*)pState);
    int hResult = pList->Close();
    if (hResult < 0)
    {
        Owner_0000000140A31210* pOwner = reinterpret_cast<Owner_0000000140A31210*>(reinterpret_cast<char*>(this) - 0x20);
        ErrorInfo_0000000140A31210 tError = pDevice->sub_0000000140A222E0(hResult);
        return pOwner->sub_0000000140A15620(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::ComputeCmdListTraits>::End", tError,
                                            "Close Failed");
    }
    return { 0, 0, 0 };
}
