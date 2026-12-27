struct IUnknown_1409CB600
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct Error_1409D5910
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_1409D5910() {}
    explicit Error_1409D5910(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_1409D5910(Error_1409D5910* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = 0;
        break;
    case (long)0x8007000E:
        pError->nCode = 2;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    case (long)0x887A0001:
    case (long)0x887A0005:
    case (long)0x887A0006:
    case (long)0x887A0007:
    case (long)0x887A0020:
        pError->nCode = 3;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    default:
        pError->nCode = 1;
        pError->nCategory = 4;
        pError->hResult = hResult;
        break;
    }
}
inline Error_1409D5910 MakeError_1409D5910(long hResult)
{
    Error_1409D5910 tError;
    SetError_1409D5910(&tError, hResult);
    return tError;
}

struct Guid;
extern const Guid g_000000014167BB18;   // 0x000000014167BB18
extern const Guid g_000000014167C350;   // 0x000000014167C350
extern const Guid g_0000000141677E00;   // 0x0000000141677E00
extern const Guid g_000000014167C5F0;   // 0x000000014167C5F0
extern const Guid g_000000014167C748;   // 0x000000014167C748

struct IDXGIAdapter_1409C8C80;
struct ID3D11Device_1409C8C80
{
    virtual long __stdcall QueryInterface(const Guid& riid, void** ppObject);   // 0x00
};
struct ID3D11DeviceContext_1409C8C80
{
    virtual long __stdcall QueryInterface(const Guid& riid, void** ppObject);   // 0x00
};
// The card maker's own library, which makes the device in place of the system's
struct Extension_1409C8C80
{
    virtual void sub_v000();
    virtual Error_1409D5910 CreateDevice(void* pLibrary, const void* pSettings, IDXGIAdapter_1409C8C80* pAdapter, unsigned int nFlags, const int* pFeatureLevels, int nFeatureLevels, ID3D11Device_1409C8C80** ppDevice, int* pFeatureLevel, ID3D11DeviceContext_1409C8C80** ppContext);   // 0x08
    virtual void sub_v010();
    virtual void OnDeviceCreated(ID3D11Device_1409C8C80* pDevice, int nFeatureLevel, ID3D11DeviceContext_1409C8C80* pContext);   // 0x18
};
struct Adapter_1409C8C80
{
    char unk000[0xE0];
    IDXGIAdapter_1409C8C80* pAdapter;         // 0x0E0
};
struct DeviceCaps_1409C8C80
{
    char unk000[0x11];
    bool bInitialized;                  // 0x011
};
struct DeviceObjects_1409C8C80
{
    char unk000[0x20];
    ID3D11Device_1409C8C80* pDevice;          // 0x020
    void* pDevice1;                     // 0x028
    void* pDevice2;                     // 0x030
    void* pDevice3;                     // 0x038
    void* pDevice4;                     // 0x040
    ID3D11DeviceContext_1409C8C80* pContext;  // 0x048
    void* pContext1;                    // 0x050
    int nFeatureLevel;                  // 0x058
    Extension_1409C8C80* pExtension;          // 0x060
};
struct Instance_1409C8C80
{
    char unk000[0x34];
    unsigned int nDebugLevel;           // 0x034
    char unk038[0x48 - 0x38];
    char aSettings[0x24];               // 0x048
    int nForcedFeatureLevel;            // 0x06C
    char unk070[0x78 - 0x70];
    void* pLibrary;                     // 0x078

    Error_1409D5910 CreateDevice(Adapter_1409C8C80* pAdapter, DeviceCaps_1409C8C80* pCaps, DeviceObjects_1409C8C80* pObjects);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the instance logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};
void sub_00000001409C8EF0(Instance_1409C8C80* pInstance, Adapter_1409C8C80* pAdapter, DeviceObjects_1409C8C80* pObjects, DeviceCaps_1409C8C80* pCaps);   // 0x00000001409C8EF0

inline bool Failed_1409C8C80(const Error_1409D5910& tError)
{
    return tError.nCode != 0;
}
template <class T, int N>
inline int Count_1409C8C80(const T (&)[N])
{
    return N;
}

// pm_dx11::Instance::CreateDevice: makes the device at the highest feature level that works, 11.1 first and then
// the older ones, or at the one that was asked for, and gets the newer interfaces from it.
// 0x00000001409C8C80
Error_1409D5910 Instance_1409C8C80::CreateDevice(Adapter_1409C8C80* pAdapter, DeviceCaps_1409C8C80* pCaps, DeviceObjects_1409C8C80* pObjects)
{
    unsigned int nFlags = 0x80;
    if (nDebugLevel >= 1)
        nFlags |= 0x2;
    auto tCreate = [pObjects, this, &pAdapter, &nFlags](const int* pFeatureLevels, int nFeatureLevels)
    {
        return pObjects->pExtension->CreateDevice(pLibrary, aSettings, pAdapter->pAdapter, nFlags, pFeatureLevels, nFeatureLevels, &pObjects->pDevice, &pObjects->nFeatureLevel, &pObjects->pContext);
    };
    Error_1409D5910 tError;
    if (nForcedFeatureLevel)
    {
        tError = tCreate(&nForcedFeatureLevel, 1);
    }
    else
    {
        const int nFeatureLevel = 0xB100;
        tError = tCreate(&nFeatureLevel, 1);
        if (Failed_1409C8C80(tError))
        {
            const int aFeatureLevels[] = { 0xB000, 0xA100, 0xA000, 0x9300, 0x9200, 0x9100 };
            tError = tCreate(aFeatureLevels, Count_1409C8C80(aFeatureLevels));
        }
    }
    if (Failed_1409C8C80(tError) || !pObjects->pDevice)
    {
        return sub_00000001409A2A10(2, "pm_dx11::Instance::CreateDevice", tError, "D3D11CreateDevice Failed");
    }
    pObjects->pExtension->OnDeviceCreated(pObjects->pDevice, pObjects->nFeatureLevel, pObjects->pContext);
    pObjects->pDevice->QueryInterface(g_000000014167BB18, &pObjects->pDevice1);
    pObjects->pDevice->QueryInterface(g_000000014167C350, &pObjects->pDevice2);
    pObjects->pDevice->QueryInterface(g_0000000141677E00, &pObjects->pDevice3);
    pObjects->pDevice->QueryInterface(g_000000014167C5F0, &pObjects->pDevice4);
    pObjects->pContext->QueryInterface(g_000000014167C748, &pObjects->pContext1);
    if (!pCaps->bInitialized)
    {
        sub_00000001409C8EF0(this, pAdapter, pObjects, pCaps);
    }
    return Error_1409D5910(0);
}
