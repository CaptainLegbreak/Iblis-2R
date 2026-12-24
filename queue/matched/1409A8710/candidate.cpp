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

// An output the device knows, with the monitor it shows on.
struct Display_1409A8710
{
    char pad0[0x20];
    void* hMonitor;            // 0x20
};

struct Adapter_1409A8710
{
    char pad0[0x130];
    Display_1409A8710** ppDisplays;   // 0x130
    unsigned long long nDisplays;     // 0x138
};

struct Device_1409A84E0
{
    char pad0[0x28];
    Adapter_1409A8710** ppAdapters;   // 0x28
    unsigned long long nAdapters;     // 0x30
    char pad38[0x10];
    IDXGIFactory1* pFactory;   // 0x48
};

IDXGIOutput* sub_00000001409A84E0(Device_1409A84E0* pThis, HWND__* hWnd);   // 0x00000001409A84E0

struct Window_1409A8710
{
    void* p00;
    HWND__* hWnd;              // 0x08
};

// Finds the known display on the monitor that covers the largest part of the window, or null.
// 0x00000001409A8710
Display_1409A8710* sub_00000001409A8710(Device_1409A84E0* pThis, Window_1409A8710* pWindow)
{
    IDXGIOutput* pOutput = sub_00000001409A84E0(pThis, pWindow->hWnd);
    if (pOutput) {
        DXGI_OUTPUT_DESC tDesc;
        pOutput->GetDesc(&tDesc);
        Adapter_1409A8710** ppAdapterEnd = pThis->ppAdapters + pThis->nAdapters;
        for (Adapter_1409A8710** ppAdapter = pThis->ppAdapters; ppAdapter != ppAdapterEnd; ++ppAdapter)
        {
            Adapter_1409A8710* pAdapter = *ppAdapter;
            Display_1409A8710** ppDisplayEnd = pAdapter->ppDisplays + pAdapter->nDisplays;
            for (Display_1409A8710** ppDisplay = pAdapter->ppDisplays; ppDisplay != ppDisplayEnd; ++ppDisplay)
            {
                Display_1409A8710* pDisplay = *ppDisplay;
                if (pDisplay->hMonitor == tDesc.Monitor)
                    return pDisplay;
            }
        }
        pOutput->Release();
        return nullptr;
    } return nullptr;
}
