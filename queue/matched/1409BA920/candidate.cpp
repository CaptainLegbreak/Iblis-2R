// pm_dx12::CopyCmdListImpl<pm_dx12::CopyCmdListTraits>::End: closes the command list; a failed Close is reported
// through the owner's error helper.
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Device_00000001409BA920
{
    ErrorInfo_00000001409BA920 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
};

struct ID3D12GraphicsCommandList_00000001409BA920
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

struct Owner_00000001409BA920
{
    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat);   // 0x00000001409A2A10
};

struct Slot_1409ABFC0;
long sub_00000001409ABFC0(Slot_1409ABFC0* pSlot);   // 0x00000001409ABFC0

struct CopyCmdListImpl_00000001409BA920
{
    void* pVtbl;                                        // 0x00
    Device_00000001409BA920* pDevice;                   // 0x08
    ID3D12GraphicsCommandList_00000001409BA920* pList;  // 0x10
    char pad0x18[0x18];
    bool bRecording;                                    // 0x30
    void* pState;                                       // 0x38

    ErrorInfo_00000001409BA920 End();
};

// 0x00000001409BA920
ErrorInfo_00000001409BA920 CopyCmdListImpl_00000001409BA920::End()
{
    bRecording = false;
    sub_00000001409ABFC0((Slot_1409ABFC0*)pState);
    int hResult = pList->Close();
    if (hResult < 0)
    {
        Owner_00000001409BA920* pOwner = reinterpret_cast<Owner_00000001409BA920*>(reinterpret_cast<char*>(this) - 0x20);
        ErrorInfo_00000001409BA920 tError = pDevice->sub_00000001409AF6D0(hResult);
        return pOwner->sub_00000001409A2A10(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::CopyCmdListTraits>::End", tError,
                                            "Close Failed");
    }
    return { 0, 0, 0 };
}
