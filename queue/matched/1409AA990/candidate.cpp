// pm_api::PlatformInstance::CreateDevice: picks the backend for the description's API (9 stands for 3), then creates
// the device on the adapter the description names, or on the first of the instance's adapters that works. With no
// backend, or no adapter that works, it reports the failure.
struct ErrorInfo_00000001409BA920
{
    unsigned char nKind;                        // 0x00
    unsigned char nFlag;                        // 0x01
    int nValue;                                 // 0x04

    ErrorInfo_00000001409BA920() {}
    ErrorInfo_00000001409BA920(unsigned char k, unsigned char f, int n) : nKind(k), nFlag(f), nValue(n) {}
};

struct Backend_1409AA990;
struct Adapter_1409AA990;
struct Output_1409AA990;

struct DeviceDesc_1409AA990
{
    unsigned char nApi;                         // 0x00
    Adapter_1409AA990* pAdapter;                // 0x08
};

struct PlatformInstance_1409AA990
{
    char pad000[0x270];
    Adapter_1409AA990** ppAdapters;             // 0x270
    unsigned long long nAdapters;               // 0x278

    ErrorInfo_00000001409BA920 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409BA920 tInfo, const char* szWhat, ...);   // 0x00000001409A2A10
    Backend_1409AA990* sub_00000001409AACC0(unsigned char nApi);   // 0x00000001409AACC0
    ErrorInfo_00000001409BA920 sub_00000001409AA7B0(Adapter_1409AA990* pAdapter, unsigned char nApi, Backend_1409AA990* pBackend, const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut, bool bNamed);   // 0x00000001409AA7B0
    ErrorInfo_00000001409BA920 CreateDevice(const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut);
};

// 0x00000001409AA990
ErrorInfo_00000001409BA920 PlatformInstance_1409AA990::CreateDevice(const DeviceDesc_1409AA990* pDesc, Output_1409AA990* pOut)
{
    const unsigned char nApi = pDesc->nApi != 9 ? pDesc->nApi : 3;
    Backend_1409AA990* pBackend = sub_00000001409AACC0(nApi);
    if (!pBackend)
        return sub_00000001409A2A10(2, "pm_api::PlatformInstance::CreateDevice", ErrorInfo_00000001409BA920(1, 0, 0), "Unsupported API Backend");
    if (!pDesc->pAdapter)
    {
        for (Adapter_1409AA990** pp = ppAdapters, **ppEnd = ppAdapters + nAdapters; pp != ppEnd; ++pp)
        {
            if (!sub_00000001409AA7B0(*pp, nApi, pBackend, pDesc, pOut, false).nKind)
                return ErrorInfo_00000001409BA920(0, 0, 0);
        }
        return sub_00000001409A2A10(2, "pm_api::PlatformInstance::CreateDevice", ErrorInfo_00000001409BA920(1, 0, 0), "No Compatible Gpus Found");
    }
    return sub_00000001409AA7B0(pDesc->pAdapter, nApi, pBackend, pDesc, pOut, true);
}
