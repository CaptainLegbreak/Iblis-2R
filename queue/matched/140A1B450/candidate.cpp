struct HWND__;
struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};
extern "C" __declspec(dllimport) int __stdcall GetWindowRect(HWND__* hWnd, tagRECT* pRect);

struct DXGI_OUTPUT_DESC
{
    wchar_t DeviceName[32];
    tagRECT DesktopCoordinates;
    int AttachedToDesktop;
    int Rotation;
    void* Monitor;
};

struct IDXGIOutput
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall SetPrivateData();
    virtual long __stdcall SetPrivateDataInterface();
    virtual long __stdcall GetPrivateData();
    virtual long __stdcall GetParent();
    virtual long __stdcall GetDesc(DXGI_OUTPUT_DESC* pDesc);
};

struct IDXGIAdapter1
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall SetPrivateData();
    virtual long __stdcall SetPrivateDataInterface();
    virtual long __stdcall GetPrivateData();
    virtual long __stdcall GetParent();
    virtual long __stdcall EnumOutputs(unsigned int nOutput, IDXGIOutput** ppOutput);
};

struct IDXGIFactory1
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall SetPrivateData();
    virtual long __stdcall SetPrivateDataInterface();
    virtual long __stdcall GetPrivateData();
    virtual long __stdcall GetParent();
    virtual long __stdcall EnumAdapters();
    virtual long __stdcall MakeWindowAssociation();
    virtual long __stdcall GetWindowAssociation();
    virtual long __stdcall CreateSwapChain();
    virtual long __stdcall CreateSoftwareAdapter();
    virtual long __stdcall EnumAdapters1(unsigned int nAdapter, IDXGIAdapter1** ppAdapter);
};

struct Device_140A1B0F0
{
    char pad0[0x48];
    IDXGIFactory1* pFactory;   // 0x48
};

IDXGIOutput* sub_0000000140A1B0F0(Device_140A1B0F0* pThis, HWND__* hWnd);   // 0x0000000140A1B0F0

struct DXGI_OUTPUT_DESC1
{
    wchar_t DeviceName[32];
    tagRECT DesktopCoordinates;
    int AttachedToDesktop;
    int Rotation;
    void* Monitor;
    unsigned int BitsPerColor;
    int ColorSpace;
    float RedPrimary[2];
    float GreenPrimary[2];
    float BluePrimary[2];
    float WhitePoint[2];
    float MinLuminance;
    float MaxLuminance;
    float MaxFullFrameLuminance;
};

struct IDXGIOutput6_140A1B450
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual long __stdcall GetDesc1(DXGI_OUTPUT_DESC1* pDesc);
};

extern const char g_0000000141763630[];   // 0x0000000141763630

struct Window_140A1B450
{
    void* p00;
    HWND__* hWnd;               // 0x08
};

// What the display covering the window reports about HDR.
struct HdrInfo_140A1B450
{
    bool bHdr;                  // 0x00
    float fMinLuminance;        // 0x04
    float fMaxLuminance;        // 0x08
    float fMaxFullFrameLuminance; // 0x0C
    float aRedPrimary[2];       // 0x10
    float aGreenPrimary[2];     // 0x18
    float aBluePrimary[2];      // 0x20
    float aWhitePoint[2];       // 0x28
};

// Reads the HDR details of the output that shows most of the window; all zero when it can't.
// 0x0000000140A1B450
void sub_0000000140A1B450(Device_140A1B0F0* pThis, Window_140A1B450* pWindow, HdrInfo_140A1B450* pInfo)
{
    *pInfo = {};
    IDXGIOutput* pOutput = sub_0000000140A1B0F0(pThis, pWindow->hWnd);
    if (!pOutput)
        return;
    IDXGIOutput6_140A1B450* pOutput6;
    if (pOutput->QueryInterface(g_0000000141763630, (void**)&pOutput6) >= 0)
    {
        DXGI_OUTPUT_DESC1 tDesc;
        if (pOutput6->GetDesc1(&tDesc) >= 0)
        {
            pInfo->bHdr = tDesc.ColorSpace == 12 || tDesc.ColorSpace == 1;
            pInfo->fMinLuminance = tDesc.MinLuminance;
            pInfo->fMaxLuminance = tDesc.MaxLuminance;
            pInfo->fMaxFullFrameLuminance = tDesc.MaxFullFrameLuminance;
            pInfo->aRedPrimary[0] = tDesc.RedPrimary[0];
            pInfo->aRedPrimary[1] = tDesc.RedPrimary[1];
            pInfo->aGreenPrimary[0] = tDesc.GreenPrimary[0];
            pInfo->aGreenPrimary[1] = tDesc.GreenPrimary[1];
            pInfo->aBluePrimary[0] = tDesc.BluePrimary[0];
            pInfo->aBluePrimary[1] = tDesc.BluePrimary[1];
            pInfo->aWhitePoint[0] = tDesc.WhitePoint[0];
            pInfo->aWhitePoint[1] = tDesc.WhitePoint[1];
        }
        pOutput6->Release();
    }
    pOutput->Release();
}
