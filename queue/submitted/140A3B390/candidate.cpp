extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

struct Error_140A48600
{
    char nCode;                         // 0x00
    char nCategory;                     // 0x01
    long hResult;                       // 0x04

    Error_140A48600() {}
    explicit Error_140A48600(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};

inline void SetError_140A48600(Error_140A48600* pError, long hResult)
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
inline Error_140A48600 MakeError_140A48600(long hResult)
{
    Error_140A48600 tError;
    SetError_140A48600(&tError, hResult);
    return tError;
}

// L"d3d11.dll"
extern const wchar_t g_0000000141765010[];   // 0x0000000141765010

// The parts of the game's instance description the instance keeps
struct Limits_140A3B390
{
    int aValues[4];                     // 0x00
    int aMore[2];                       // 0x10
};
struct Options_140A3B390
{
    int aValues[9];                     // 0x00
};
struct InstanceDesc_140A3B390
{
    char pad00[0x14];
    Limits_140A3B390 tLimits;           // 0x14
    char pad2C[0x30 - 0x2C];
    Options_140A3B390 tOptions;         // 0x30
    char pad54[0x68 - 0x54];
    int nFlags;                         // 0x68
};

struct Instance_140A3B390
{
    char pad00[0x30];
    Limits_140A3B390 tLimits;           // 0x30
    Options_140A3B390 tOptions;         // 0x48
    int nFlags;                         // 0x6C
    void* hD3D11;                       // 0x70
    void* pfnD3D11CreateDevice;         // 0x78

    Error_140A48600 Init(const InstanceDesc_140A3B390* pDesc);
    Error_140A48600 sub_0000000140A15620(int nSeverity, const char* szFunction, Error_140A48600 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the instance logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx11::Instance::Init: keeps the description's settings and loads d3d11.dll and its D3D11CreateDevice.
// 0x0000000140A3B390
Error_140A48600 Instance_140A3B390::Init(const InstanceDesc_140A3B390* pDesc)
{
    tLimits = pDesc->tLimits;
    tOptions = pDesc->tOptions;
    nFlags = pDesc->nFlags;
    hD3D11 = LoadLibraryW(g_0000000141765010);
    if (!hD3D11)
        return sub_0000000140A15620(2, "pm_dx11::Instance::Init", MakeError_140A48600(GetLastError()), "LoadLibrary(%s) Failed", "d3d11.dll");
    const char* szCreateDevice = "D3D11CreateDevice";
    pfnD3D11CreateDevice = GetProcAddress(hD3D11, szCreateDevice);
    if (!pfnD3D11CreateDevice)
        return sub_0000000140A15620(2, "pm_dx11::Instance::Init", MakeError_140A48600(GetLastError()), "GetProcAddress(%s) Failed", szCreateDevice);
    return Error_140A48600(0);
}
