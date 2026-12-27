extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void* hLibModule);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct IUnknown_1409AB9C0
{
    virtual long QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
};
struct DXGI_ADAPTER_DESC1_1409AB9C0
{
    wchar_t Description[128];               // 0x000
    unsigned int VendorId;                  // 0x100
    unsigned int DeviceId;                  // 0x104
    unsigned int SubSysId;                  // 0x108
    unsigned int Revision;                  // 0x10C
    unsigned long long DedicatedVideoMemory;    // 0x110
    unsigned long long DedicatedSystemMemory;   // 0x118
    unsigned long long SharedSystemMemory;  // 0x120
    unsigned int AdapterLuid[2];            // 0x128
    unsigned int Flags;                     // 0x130
};
struct D3D11_FEATURE_DATA_D3D11_OPTIONS2_1409AB9C0
{
    int PSSpecifiedStencilRefSupported;     // 0x00
    int TypedUAVLoadAdditionalFormats;      // 0x04
    int ROVsSupported;                      // 0x08
    int ConservativeRasterizationTier;      // 0x0C
    int TiledResourcesTier;                 // 0x10
    int MapOnDefaultTextures;               // 0x14
    int StandardSwizzle;                    // 0x18
    int UnifiedMemoryArchitecture;          // 0x1C
};
struct IDXGIAdapter1_1409AB9C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual long GetDesc1(DXGI_ADAPTER_DESC1_1409AB9C0* pDesc);   // 0x50
};
struct ID3D11Device_1409AB9C0
{
    virtual long QueryInterface(const void* pId, void** ppObject);   // 0x00
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual long CheckFeatureSupport(int nFeature, void* pData, unsigned int nSize);   // 0x108
};

typedef long (__stdcall *D3D11CreateDevice_1409AB9C0)(IDXGIAdapter1_1409AB9C0* pAdapter, int nDriver, void* hSoftware, unsigned int nFlags,
    const int* pLevels, unsigned int nLevels, unsigned int nVersion, ID3D11Device_1409AB9C0** ppDevice, int* pLevel, IUnknown_1409AB9C0** ppContext);

extern const wchar_t g_0000000141677DE8[];   // 0x0000000141677DE8
extern const char g_0000000141677E00[];   // 0x0000000141677E00

struct Adapter_1409AB9C0
{
    char aUnknown00[0x22];
    unsigned char nKind;                    // 0x22
    char aUnknown23[0xE0 - 0x23];
    IDXGIAdapter1_1409AB9C0* pAdapter;            // 0xE0
};

template <class F> struct Guard_1409AB9C0
{
    F tFunc;

    Guard_1409AB9C0(F f) : tFunc(f) {}
    ~Guard_1409AB9C0() { tFunc(); }
};
template <class T> inline void SafeRelease_1409AB9C0(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}

// What kind of card it is: 2 for one that shares the processor's memory, 3 for one with memory of its own.
inline unsigned char GetKind_1409AB9C0(IDXGIAdapter1_1409AB9C0* pAdapter)
{
    unsigned char nKind = 2;
    DXGI_ADAPTER_DESC1_1409AB9C0 tDesc;
    memset(&tDesc, 0, sizeof(tDesc));
    if (pAdapter->GetDesc1(&tDesc) >= 0 && tDesc.DedicatedVideoMemory > 0x20000000)
        nKind = 3;
    void* hD3D11 = nullptr;
    ID3D11Device_1409AB9C0* pDevice = nullptr;
    ID3D11Device_1409AB9C0* pDevice3 = nullptr;
    IUnknown_1409AB9C0* pContext = nullptr;
    auto tClean = [&]
    {
        SafeRelease_1409AB9C0(pDevice);
        SafeRelease_1409AB9C0(pDevice3);
        SafeRelease_1409AB9C0(pContext);
        if (hD3D11)
            FreeLibrary(hD3D11);
    };
    Guard_1409AB9C0<decltype(tClean)> tGuard(tClean);
    hD3D11 = LoadLibraryW(g_0000000141677DE8);
    if (!hD3D11)
        return nKind;
    D3D11CreateDevice_1409AB9C0 pfnCreate = (D3D11CreateDevice_1409AB9C0)GetProcAddress(hD3D11, "D3D11CreateDevice");
    if (!pfnCreate)
        return nKind;
    if (pfnCreate(pAdapter, 0, nullptr, 0, nullptr, 0, 7, &pDevice, nullptr, &pContext) < 0)
        return nKind;
    if (pDevice->QueryInterface(g_0000000141677E00, (void**)&pDevice3) < 0)
        return nKind;
    D3D11_FEATURE_DATA_D3D11_OPTIONS2_1409AB9C0 tOptions;
    memset(&tOptions, 0, sizeof(tOptions));
    if (pDevice3->CheckFeatureSupport(14, &tOptions, sizeof(tOptions)) < 0)
        return nKind;
    if (!tOptions.UnifiedMemoryArchitecture)
        nKind = 3;
    return nKind;
}

// 0x00000001409AB9C0
void sub_00000001409AB9C0(void* pInstance, Adapter_1409AB9C0* pAdapter)
{
    pAdapter->nKind = GetKind_1409AB9C0(pAdapter->pAdapter);
}
