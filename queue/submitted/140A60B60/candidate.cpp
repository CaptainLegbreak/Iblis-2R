struct HINSTANCE__;
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryW(const wchar_t* szFile);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* hModule, const char* szName);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* hModule);

struct IUnknown_140A60B60
{
    virtual long __stdcall QueryInterface(const void* pId, void** ppObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
};
struct IDXGIAdapter;
struct ID3D11Device : IUnknown_140A60B60 {};
struct ID3D11DeviceContext : IUnknown_140A60B60 {};

// D3D11CreateDevice's signature.
typedef long (__stdcall* PFN_D3D11_CREATE_DEVICE_140A60820)(IDXGIAdapter* pAdapter, int DriverType, void* Software,
    unsigned int Flags, const int* pFeatureLevels, unsigned int FeatureLevels, unsigned int SDKVersion,
    ID3D11Device** ppDevice, int* pFeatureLevel, ID3D11DeviceContext** ppImmediateContext);

// Releases an interface and forgets it.
template <class T>
__forceinline void SafeRelease(T*& p)
{
    if (p)
    {
        p->Release();
        p = nullptr;
    }
}
struct Item_140A610F0
{
    unsigned short n00;                 // 0x00
    unsigned short nCode;               // 0x02: low byte the variant, high byte the kind
};

// Maps an item's kind (and, for kind 1, its variant) to a category; 0 for kinds it does not know.
// 0x0000000140A610F0
static __declspec(noinline) unsigned char sub_0000000140A610F0(const Item_140A610F0* pItem)
{
    unsigned int nCode = pItem->nCode;
    unsigned int nVariantLocal = nCode & 0xFF;
    unsigned int& nVariant = nVariantLocal;
    unsigned int nKind = nCode & 0xFF00;
    switch (nKind)
    {
    case 0x100:
        switch (nVariant)
        {
        case 0x50:
        case 0x55:
        case 0x57:
        case 0x60:
            return 2;
        }
        return 1;
    case 0x400:
    case 0xA00:
    case 0xC00:
    case 0xD00:
        return 3;
    case 0xF00:
        return 2;
    case 0x900:
    case 0x1900:
        return 7;
    case 0xB00:
    case 0x1600:
        return 5;
    case 0x2200:
        return 4;
    case 0x3100:
        return 6;
    case 0x3E00:
    case 0x5900:
        return 8;
    case 0x5A00:
        return 9;
    case 0x8A00:
        return 10;
    }
    return 0;
}

void sub_0000000140A60D00(unsigned char* pCategory, void* pFirst, void* pSecond);   // 0x0000000140A60D00
extern const wchar_t g_0000000141765010[];   // 0x0000000141765010

struct Adapter_140A60B60
{
    void* unk0x00[2];
    IDXGIAdapter* pAdapter;                 // 0x10
};
struct AdapterInfo_140A60B60
{
    char unk0x00[0x78];
    unsigned char nCategory;                // 0x78
};

// Fills in what the adapter's own device tells: its category by name, then its features through a throwaway device.
// 0x0000000140A60B60
void sub_0000000140A60B60(Adapter_140A60B60* pAdapter, AdapterInfo_140A60B60* pInfo)
{
    unsigned char* pCategory = &pInfo->nCategory;
    *pCategory = sub_0000000140A610F0((const Item_140A610F0*)((char*)pInfo + 2));
    IDXGIAdapter* pHandle = pAdapter->pAdapter;
    ID3D11Device* pDevice = nullptr;
    ID3D11DeviceContext* pContext = nullptr;
    HINSTANCE__* hModule = LoadLibraryW(g_0000000141765010);
    if (!hModule)
    {
        SafeRelease(pDevice);
        SafeRelease(pContext);
        return;
    }
    PFN_D3D11_CREATE_DEVICE_140A60820 pfnCreate = (PFN_D3D11_CREATE_DEVICE_140A60820)GetProcAddress(hModule, "D3D11CreateDevice");
    if (!pfnCreate)
    {
        SafeRelease(pDevice);
        SafeRelease(pContext);
    }
    else
    {
        if (pfnCreate(pHandle, 0, nullptr, 0, nullptr, 0, 7, &pDevice, nullptr, &pContext) >= 0)
            sub_0000000140A60D00(pCategory, pDevice, pContext);
        SafeRelease(pDevice);
        SafeRelease(pContext);
    }
    FreeLibrary(hModule);
}
