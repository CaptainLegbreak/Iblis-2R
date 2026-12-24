// pm_api::PlatformInstance::CreateDevice: picks the backend for the description's API (9 stands for 3), then creates
// the device on the adapter the description names, or on the first of the instance's adapters that works. With no
// backend, or no adapter that works, it reports the failure.
struct ErrorInfo_0000000140A2D530
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_0000000140A2D530() {}
    ErrorInfo_0000000140A2D530(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Backend_140A1D5A0;
struct Adapter_140A1D5A0;
struct Output_140A1D5A0;

struct DeviceDesc_140A1D5A0
{
    unsigned char nApi;                         // 0x00
    Adapter_140A1D5A0* pAdapter;                // 0x08
};

struct PlatformInstance_140A1D5A0
{
    char pad000[0x270];
    Adapter_140A1D5A0** ppAdapters;             // 0x270
    unsigned long long nAdapters;               // 0x278

    ErrorInfo_0000000140A2D530 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2D530 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    Backend_140A1D5A0* sub_0000000140A1D8D0(unsigned char nApi);   // 0x0000000140A1D8D0
    ErrorInfo_0000000140A2D530 sub_0000000140A1D3C0(Adapter_140A1D5A0* pAdapter, unsigned char nApi, Backend_140A1D5A0* pBackend, const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut, bool bNamed);   // 0x0000000140A1D3C0
    ErrorInfo_0000000140A2D530 CreateDevice(const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut);
};

// 0x0000000140A1D5A0
ErrorInfo_0000000140A2D530 PlatformInstance_140A1D5A0::CreateDevice(const DeviceDesc_140A1D5A0* pDesc, Output_140A1D5A0* pOut)
{
    const unsigned char nApi = pDesc->nApi != 9 ? pDesc->nApi : 3;
    Backend_140A1D5A0* pBackend = sub_0000000140A1D8D0(nApi);
    if (!pBackend)
        return sub_0000000140A15620(2, "pm_api::PlatformInstance::CreateDevice", ErrorInfo_0000000140A2D530(1, 0, 0), "Unsupported API Backend");
    if (!pDesc->pAdapter)
    {
        for (Adapter_140A1D5A0** pp = ppAdapters, **ppEnd = ppAdapters + nAdapters; pp != ppEnd; ++pp)
        {
            if (!sub_0000000140A1D3C0(*pp, nApi, pBackend, pDesc, pOut, false).nKind)
                return ErrorInfo_0000000140A2D530(0, 0, 0);
        }
        return sub_0000000140A15620(2, "pm_api::PlatformInstance::CreateDevice", ErrorInfo_0000000140A2D530(1, 0, 0), "No Compatible Gpus Found");
    }
    return sub_0000000140A1D3C0(pDesc->pAdapter, nApi, pBackend, pDesc, pOut, true);
}
