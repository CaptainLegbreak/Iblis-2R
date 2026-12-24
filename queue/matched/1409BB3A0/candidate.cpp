#include <new>
// pm_dx12::CopyCmdListImpl<pm_dx12::CmdListTraits>::End: flushes pending barriers, closes the command list; a
// failed Close is reported through the owner's error helper, whose result is returned when it is an error.
struct ErrorInfo_00000001409BB3A0
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Device_00000001409BB3A0
{
    ErrorInfo_00000001409BB3A0 sub_00000001409AF6D0(int hResult);   // 0x00000001409AF6D0
};

struct ID3D12GraphicsCommandList_00000001409BB3A0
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

struct Owner_00000001409BB3A0
{
    ErrorInfo_00000001409BB3A0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BB3A0 tInfo, const char* szWhat);   // 0x00000001409A2A10
};

struct Slot_1409ABFC0;
long sub_00000001409ABFC0(Slot_1409ABFC0* pSlot);   // 0x00000001409ABFC0
void sub_00000001409C4B20(char* pOuter);   // 0x00000001409C4B20

// The object around an interface pointer (null stays null, as a checked downcast has it).
inline Owner_00000001409BB3A0* Outer(void* p) { return p ? (Owner_00000001409BB3A0*)((char*)p - 0x20) : nullptr; }
struct CopyCmdListImpl_00000001409BB3A0
{
    void* pVtbl;                                        // 0x00
    Device_00000001409BB3A0* pDevice;                   // 0x08
    ID3D12GraphicsCommandList_00000001409BB3A0* pList;  // 0x10
    char pad0x18[0x8];
    void* pPending;                                     // 0x20
    char pad0x28[0x8];
    bool bRecording;                                    // 0x30
    void* pState;                                       // 0x38

    ErrorInfo_00000001409BB3A0 End();
};

// 0x00000001409BB3A0
ErrorInfo_00000001409BB3A0 CopyCmdListImpl_00000001409BB3A0::End()
{
    if (pPending)
        sub_00000001409C4B20((char*)Outer(this));
    bRecording = false;
    sub_00000001409ABFC0((Slot_1409ABFC0*)pState);
    int hResult = pList->Close();
    if (hResult < 0)
    {
        ErrorInfo_00000001409BB3A0 tError = pDevice->sub_00000001409AF6D0(hResult);
        new (&tError) ErrorInfo_00000001409BB3A0(Outer(this)->sub_00000001409A2A10(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::ComputeCmdListTraits>::End", tError,
                                                                          "Close Failed"));
        if (tError.nKind)
            return tError;
    }
    return { 0, 0, 0 };
}
