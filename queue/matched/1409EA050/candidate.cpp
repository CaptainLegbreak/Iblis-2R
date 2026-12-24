// pm_dx12::Instance::CreateDevice: creates the D3D12 device for an adapter (at the instance's feature level, 11_0 by
// default) through the device's creator, asks it for its newer interfaces and, unless the options say not to, sets
// it up further. A failed creation is reported.
struct ErrorInfo_00000001409B96A0
{
    unsigned char nKind;
    unsigned char nFlag;
    int nValue;
    ErrorInfo_00000001409B96A0() : nKind(0), nFlag(0), nValue(0) {}
};

struct GUID_1409EA050
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

extern const GUID_1409EA050 g_000000014167ACA0;   // 0x000000014167ACA0
extern const GUID_1409EA050 g_000000014167CDE8;   // 0x000000014167CDE8
extern const GUID_1409EA050 g_000000014167CDC8;   // 0x000000014167CDC8
extern const GUID_1409EA050 g_000000014167A8A8;   // 0x000000014167A8A8
extern const GUID_1409EA050 g_000000014167CDD8;   // 0x000000014167CDD8
extern const GUID_1409EA050 g_000000014167CE18;   // 0x000000014167CE18
extern const GUID_1409EA050 g_000000014167CE08;   // 0x000000014167CE08
extern const GUID_1409EA050 g_000000014167CE38;   // 0x000000014167CE38
extern const GUID_1409EA050 g_000000014167CE28;   // 0x000000014167CE28

struct IUnknown_1409EA050
{
    virtual long QueryInterface(const GUID_1409EA050& riid, void** ppvObject);   // 0x00
};

struct Adapter_1409EA050;
struct Options_1409EA050
{
    char pad00[0x11];
    bool bSkipSetup;                        // 0x11
};

struct Creator_1409EA050
{
    virtual void Slot0();
    virtual ErrorInfo_00000001409B96A0 Create(void* pContext, void* pSettings, Adapter_1409EA050* pAdapter, int nFeatureLevel, IUnknown_1409EA050** ppDevice);   // 0x08
};

struct Device_1409EA050
{
    char pad00[0x20];
    IUnknown_1409EA050* pDevice;            // 0x20
    void* apDevices[9];                     // 0x28: ID3D12Device1 .. 9
    Creator_1409EA050* pCreator;            // 0x70
};

struct Instance_1409EA050
{
    char pad000[0x38];
    void* pContext;                         // 0x38
    char pad040[0x90 - 0x40];
    char tSettings[0x28];                   // 0x90
    int nFeatureLevel;                      // 0xB8

    ErrorInfo_00000001409B96A0 sub_00000001409A2A10(int nCode, const char* szWhere, ErrorInfo_00000001409B96A0 tInfo, const char* szWhat, ...);   // 0x00000001409A2A10
    void sub_00000001409EA1E0(Adapter_1409EA050* pAdapter, Device_1409EA050* pDevice, Options_1409EA050* pOptions);   // 0x00000001409EA1E0
    ErrorInfo_00000001409B96A0 CreateDevice(Adapter_1409EA050* pAdapter, Options_1409EA050* pOptions, Device_1409EA050* pDevice);
};

// 0x00000001409EA050
ErrorInfo_00000001409B96A0 Instance_1409EA050::CreateDevice(Adapter_1409EA050* pAdapter, Options_1409EA050* pOptions, Device_1409EA050* pDevice)
{
    const int nLevel = nFeatureLevel ? nFeatureLevel : 0xB000;
    ErrorInfo_00000001409B96A0 tInfo = pDevice->pCreator->Create(pContext, tSettings, pAdapter, nLevel, &pDevice->pDevice);
    if (tInfo.nKind)
        return sub_00000001409A2A10(2, "pm_dx12::Instance::CreateDevice", tInfo, "D3D12CreateDevice Failed");
    pDevice->pDevice->QueryInterface(g_000000014167ACA0, &pDevice->apDevices[0]);
    pDevice->pDevice->QueryInterface(g_000000014167CDE8, &pDevice->apDevices[1]);
    pDevice->pDevice->QueryInterface(g_000000014167CDC8, &pDevice->apDevices[2]);
    pDevice->pDevice->QueryInterface(g_000000014167A8A8, &pDevice->apDevices[3]);
    pDevice->pDevice->QueryInterface(g_000000014167CDD8, &pDevice->apDevices[4]);
    pDevice->pDevice->QueryInterface(g_000000014167CE18, &pDevice->apDevices[5]);
    pDevice->pDevice->QueryInterface(g_000000014167CE08, &pDevice->apDevices[6]);
    pDevice->pDevice->QueryInterface(g_000000014167CE38, &pDevice->apDevices[7]);
    pDevice->pDevice->QueryInterface(g_000000014167CE28, &pDevice->apDevices[8]);
    if (!pOptions->bSkipSetup)
        sub_00000001409EA1E0(pAdapter, pDevice, pOptions);
    return ErrorInfo_00000001409B96A0();
}
