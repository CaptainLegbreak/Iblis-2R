#include <algorithm>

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

struct Device_1409A84E0
{
    char pad0[0x48];
    IDXGIFactory1* pFactory;   // 0x48
};

inline long ComputeIntersectionArea_1409A84E0(long ax1, long ay1, long ax2, long ay2, long bx1, long by1, long bx2, long by2)
{
    return std::max(((ax2 < bx2 ? ax2 : bx2) - (ax1 > bx1 ? ax1 : bx1)), 0L) * std::max(((ay2 < by2 ? ay2 : by2) - (ay1 > by1 ? ay1 : by1)), 0L);
}

// Finds the display output that covers the largest part of the window, or null. The caller owns the reference.
// 0x00000001409A84E0
IDXGIOutput* sub_00000001409A84E0(Device_1409A84E0* pThis, HWND__* hWnd)
{
    tagRECT tWindow;
    GetWindowRect(hWnd, &tWindow);

    IDXGIAdapter1* pAdapter = nullptr;
    IDXGIOutput* pBest = nullptr;
    float fBestArea = -1.0f;
    long hr;
    for (unsigned int nAdapter = 0; (hr = pThis->pFactory->EnumAdapters1(nAdapter, &pAdapter)) != (long)0x887A0002; ++nAdapter)
    {
        if (hr == (long)0x887A0022)
            break;
        if (!pAdapter)
            continue;

        IDXGIOutput* pOutput;
        for (unsigned int nOutput = 0; pAdapter->EnumOutputs(nOutput, &pOutput) != (long)0x887A0002; ++nOutput)
        {
            if (!pOutput)
                continue;
            const long ax1 = tWindow.left;
            const long ay1 = tWindow.top;
            const long ax2 = tWindow.right;
            const long ay2 = tWindow.bottom;
            DXGI_OUTPUT_DESC tDesc;
            if (pOutput->GetDesc(&tDesc) >= 0)
            {
                const tagRECT r = tDesc.DesktopCoordinates;
                const long bx1 = r.left;
                const long by1 = r.top;
                const long bx2 = r.right;
                const long by2 = r.bottom;
                const long nArea = ComputeIntersectionArea_1409A84E0(ax1, ay1, ax2, ay2, bx1, by1, bx2, by2);
                float fArea = (float)nArea;
                if (fArea > fBestArea)
                {
                    if (pBest)
                        pBest->Release();
                    pBest = pOutput;
                    pBest->AddRef();
                    fBestArea = fArea;
                }
            }
            pOutput->Release();
        }
        pAdapter->Release();
    }
    return pBest;
}
