// pm_dx12::Instance::CreateDevice: creates the D3D12 device for an adapter (at the instance's feature level, 11_0 by
// default) through the device's creator, asks it for its newer interfaces and, unless the options say not to, sets
// it up further. A failed creation is reported.
struct ErrorInfo_0000000140A2C2B0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_0000000140A2C2B0() : nKind(0), nFlag(0), nValue(0) {}
};

struct GUID_140A5CD40
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

extern const GUID_140A5CD40 g_00000001417680C0;   // 0x00000001417680C0
extern const GUID_140A5CD40 g_000000014176A048;   // 0x000000014176A048
extern const GUID_140A5CD40 g_000000014176A028;   // 0x000000014176A028
extern const GUID_140A5CD40 g_0000000141767AD8;   // 0x0000000141767AD8
extern const GUID_140A5CD40 g_0000000141769FF8;   // 0x0000000141769FF8
extern const GUID_140A5CD40 g_000000014176A038;   // 0x000000014176A038
extern const GUID_140A5CD40 g_000000014176A018;   // 0x000000014176A018
extern const GUID_140A5CD40 g_000000014176A088;   // 0x000000014176A088
extern const GUID_140A5CD40 g_000000014176A058;   // 0x000000014176A058

struct IUnknown_140A5CD40
{
    virtual long QueryInterface(const GUID_140A5CD40& riid, void** ppvObject);   // 0x00
};

struct Adapter_140A5CD40;
struct Options_140A5CD40
{
    char pad00[0x11];
    bool bSkipSetup;                        // 0x11
};

struct Creator_140A5CD40
{
    virtual void Slot0();
    virtual ErrorInfo_0000000140A2C2B0 Create(void* pContext, void* pSettings, Adapter_140A5CD40* pAdapter, int nFeatureLevel, IUnknown_140A5CD40** ppDevice);   // 0x08
};

struct Device_140A5CD40
{
    char pad00[0x20];
    IUnknown_140A5CD40* pDevice;            // 0x20
    void* apDevices[9];                     // 0x28: ID3D12Device1 .. 9
    Creator_140A5CD40* pCreator;            // 0x70
};

struct Instance_140A5CD40
{
    char pad000[0x38];
    void* pContext;                         // 0x38
    char pad040[0x90 - 0x40];
    char tSettings[0x28];                   // 0x90
    int nFeatureLevel;                      // 0xB8

    ErrorInfo_0000000140A2C2B0 sub_0000000140A15620(int nCode, const char* szWhere, ErrorInfo_0000000140A2C2B0 tInfo, const char* szWhat, ...);   // 0x0000000140A15620
    void sub_0000000140A5CED0(Adapter_140A5CD40* pAdapter, Device_140A5CD40* pDevice, Options_140A5CD40* pOptions);   // 0x0000000140A5CED0
    ErrorInfo_0000000140A2C2B0 CreateDevice(Adapter_140A5CD40* pAdapter, Options_140A5CD40* pOptions, Device_140A5CD40* pDevice);
};

// 0x0000000140A5CD40
ErrorInfo_0000000140A2C2B0 Instance_140A5CD40::CreateDevice(Adapter_140A5CD40* pAdapter, Options_140A5CD40* pOptions, Device_140A5CD40* pDevice)
{
    const int nLevel = nFeatureLevel ? nFeatureLevel : 0xB000;
    ErrorInfo_0000000140A2C2B0 tInfo = pDevice->pCreator->Create(pContext, tSettings, pAdapter, nLevel, &pDevice->pDevice);
    if (tInfo.nKind)
        return sub_0000000140A15620(2, "pm_dx12::Instance::CreateDevice", tInfo, "D3D12CreateDevice Failed");
    pDevice->pDevice->QueryInterface(g_00000001417680C0, &pDevice->apDevices[0]);
    pDevice->pDevice->QueryInterface(g_000000014176A048, &pDevice->apDevices[1]);
    pDevice->pDevice->QueryInterface(g_000000014176A028, &pDevice->apDevices[2]);
    pDevice->pDevice->QueryInterface(g_0000000141767AD8, &pDevice->apDevices[3]);
    pDevice->pDevice->QueryInterface(g_0000000141769FF8, &pDevice->apDevices[4]);
    pDevice->pDevice->QueryInterface(g_000000014176A038, &pDevice->apDevices[5]);
    pDevice->pDevice->QueryInterface(g_000000014176A018, &pDevice->apDevices[6]);
    pDevice->pDevice->QueryInterface(g_000000014176A088, &pDevice->apDevices[7]);
    pDevice->pDevice->QueryInterface(g_000000014176A058, &pDevice->apDevices[8]);
    if (!pOptions->bSkipSetup)
        sub_0000000140A5CED0(pAdapter, pDevice, pOptions);
    return ErrorInfo_0000000140A2C2B0();
}
