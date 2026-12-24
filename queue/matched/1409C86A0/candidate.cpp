extern "C" __declspec(dllimport) void* __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();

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

// L"d3d11.dll"
extern const wchar_t g_0000000141677DE8[];   // 0x0000000141677DE8

// The parts of the game's instance description the instance keeps
struct Limits_1409C86A0
{
    int aValues[4];                     // 0x00
    int aMore[2];                       // 0x10
};
struct Options_1409C86A0
{
    int aValues[9];                     // 0x00
};
struct InstanceDesc_1409C86A0
{
    char pad00[0x14];
    Limits_1409C86A0 tLimits;           // 0x14
    char pad2C[0x30 - 0x2C];
    Options_1409C86A0 tOptions;         // 0x30
    char pad54[0x68 - 0x54];
    int nFlags;                         // 0x68
};

struct Instance_1409C86A0
{
    char pad00[0x30];
    Limits_1409C86A0 tLimits;           // 0x30
    Options_1409C86A0 tOptions;         // 0x48
    int nFlags;                         // 0x6C
    void* hD3D11;                       // 0x70
    void* pfnD3D11CreateDevice;         // 0x78

    Error_1409D5910 Init(const InstanceDesc_1409C86A0* pDesc);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the instance logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx11::Instance::Init: keeps the description's settings and loads d3d11.dll and its D3D11CreateDevice.
// 0x00000001409C86A0
Error_1409D5910 Instance_1409C86A0::Init(const InstanceDesc_1409C86A0* pDesc)
{
    tLimits = pDesc->tLimits;
    tOptions = pDesc->tOptions;
    nFlags = pDesc->nFlags;
    hD3D11 = LoadLibraryW(g_0000000141677DE8);
    if (!hD3D11)
        return sub_00000001409A2A10(2, "pm_dx11::Instance::Init", MakeError_1409D5910(GetLastError()), "LoadLibrary(%s) Failed", "d3d11.dll");
    const char* szCreateDevice = "D3D11CreateDevice";
    pfnD3D11CreateDevice = GetProcAddress(hD3D11, szCreateDevice);
    if (!pfnD3D11CreateDevice)
        return sub_00000001409A2A10(2, "pm_dx11::Instance::Init", MakeError_1409D5910(GetLastError()), "GetProcAddress(%s) Failed", szCreateDevice);
    return Error_1409D5910(0);
}
