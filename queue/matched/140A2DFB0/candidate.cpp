#include <new>
// pm_dx12::CopyCmdListImpl<pm_dx12::CmdListTraits>::End: flushes pending barriers, closes the command list; a
// failed Close is reported through the owner's error helper, whose result is returned when it is an error.
struct ErrorInfo_0000000140A2DFB0
{
    unsigned char nKind;                    // 0x00
    unsigned char nFlag;                    // 0x01
    int nValue;                             // 0x04
};

struct Device_0000000140A2DFB0
{
    ErrorInfo_0000000140A2DFB0 sub_0000000140A222E0(int hResult);   // 0x0000000140A222E0
};

struct ID3D12GraphicsCommandList_0000000140A2DFB0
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

struct Owner_0000000140A2DFB0
{
    ErrorInfo_0000000140A2DFB0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2DFB0 tInfo, const char* szWhat);   // 0x0000000140A15620
};

struct Slot_140A1EBD0;
long sub_0000000140A1EBD0(Slot_140A1EBD0* pSlot);   // 0x0000000140A1EBD0
void sub_0000000140A37810(char* pOuter);   // 0x0000000140A37810

// The object around an interface pointer (null stays null, as a checked downcast has it).
inline Owner_0000000140A2DFB0* Outer(void* p) { return p ? (Owner_0000000140A2DFB0*)((char*)p - 0x20) : nullptr; }
struct CopyCmdListImpl_0000000140A2DFB0
{
    void* pVtbl;                                        // 0x00
    Device_0000000140A2DFB0* pDevice;                   // 0x08
    ID3D12GraphicsCommandList_0000000140A2DFB0* pList;  // 0x10
    char pad0x18[0x8];
    void* pPending;                                     // 0x20
    char pad0x28[0x8];
    bool bRecording;                                    // 0x30
    void* pState;                                       // 0x38

    ErrorInfo_0000000140A2DFB0 End();
};

// 0x0000000140A2DFB0
ErrorInfo_0000000140A2DFB0 CopyCmdListImpl_0000000140A2DFB0::End()
{
    if (pPending)
        sub_0000000140A37810((char*)Outer(this));
    bRecording = false;
    sub_0000000140A1EBD0((Slot_140A1EBD0*)pState);
    int hResult = pList->Close();
    if (hResult < 0)
    {
        ErrorInfo_0000000140A2DFB0 tError = pDevice->sub_0000000140A222E0(hResult);
        new (&tError) ErrorInfo_0000000140A2DFB0(Outer(this)->sub_0000000140A15620(2, "pm_dx12::CopyCmdListImpl<struct pm_dx12::ComputeCmdListTraits>::End", tError,
                                                                          "Close Failed"));
        if (tError.nKind)
            return tError;
    }
    return { 0, 0, 0 };
}
