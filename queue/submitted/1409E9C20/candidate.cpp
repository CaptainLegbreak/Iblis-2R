#include <malloc.h>
#include <string.h>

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

struct HINSTANCE__;
typedef long long (__stdcall* FARPROC)();
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryW(const wchar_t* lpLibFileName);
extern "C" __declspec(dllimport) HINSTANCE__* __stdcall LoadLibraryExW(const wchar_t* lpLibFileName, void* hFile, unsigned long dwFlags);
extern "C" __declspec(dllimport) FARPROC __stdcall GetProcAddress(HINSTANCE__* hModule, const char* lpProcName);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr, int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);

inline wchar_t* Widen_1409E9C20(wchar_t* szOut, const char* szText)
{
    MultiByteToWideChar(65001, 0, szText, -1, szOut, 0x3FFFFFFF);
    return szOut;
}

struct _GUID { unsigned int Data1; unsigned short Data2, Data3; unsigned char Data4[8]; };
extern const _GUID g_000000014167CDF8;   // 0x000000014167CDF8
extern const _GUID g_000000014167CE48;   // 0x000000014167CE48
extern const _GUID g_000000014158F630;   // 0x000000014158F630

struct ID3D12Debug_1409E9C20
{
    virtual long QueryInterface(const _GUID& riid, void** ppObject);   // 0x00
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
    virtual void EnableDebugLayer();   // 0x18
};

struct ID3D12Debug1_1409E9C20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual unsigned long Release();   // 0x10
    virtual void Slot3();
    virtual void SetEnableGPUBasedValidation(int bEnable);   // 0x20
};

typedef long (__stdcall* PFN_D3D12_GET_DEBUG_INTERFACE_1409E9C20)(const _GUID& riid, void** ppDebug);
typedef long (__stdcall* PFN_D3D12_ENABLE_EXPERIMENTAL_FEATURES_1409E9C20)(unsigned int nFeatures, const _GUID* pIIDs, void* pConfigs, unsigned int* pConfigSizes);

struct Debug_1409E9C20
{
    int n00;                            // 0x00
    int nApiDebug;                      // 0x04
    int nGpuDebug;                      // 0x08
    int n0C;                            // 0x0C
    int n10;                            // 0x10
    int n14;                            // 0x14
};
struct Callbacks_1409E9C20 { void* ap[4]; };
struct Paths_1409E9C20
{
    void* p00;                          // 0x00
    const char* szLibrary;              // 0x08
    bool bExperimental;                 // 0x10
};

struct InstanceDesc_1409E9C20
{
    char unk00[0x14];
    Debug_1409E9C20 tDebug;                   // 0x14
    char unk2C[0x30 - 0x2C];
    Callbacks_1409E9C20 tCallbacks;           // 0x30
    unsigned int nFlags;                // 0x50
    char unk54[0x70 - 0x54];
    Paths_1409E9C20 tPaths;                   // 0x70
};

struct Api_1409E9C20
{
    char unk000[0x288];
    int nVendor;                        // 0x288
};

struct Instance_1409E9C20
{
    char unk00[0x28];
    HINSTANCE__* hLibrary;              // 0x28
    PFN_D3D12_GET_DEBUG_INTERFACE_1409E9C20 pfnGetDebugInterface;   // 0x30
    FARPROC pfnCreateDevice;            // 0x38
    FARPROC pfnSerializeRootSignature;  // 0x40
    FARPROC pfnSerializeVersionedRootSignature;   // 0x48
    PFN_D3D12_ENABLE_EXPERIMENTAL_FEATURES_1409E9C20 pfnEnableExperimentalFeatures;   // 0x50
    char unk58[0x70 - 0x58];
    Api_1409E9C20* pApi;                      // 0x70
    Debug_1409E9C20 tDebug;                   // 0x78
    Callbacks_1409E9C20 tCallbacks;           // 0x90
    unsigned int nFlags;                // 0xB0
    Paths_1409E9C20 tPaths;                   // 0xB8

    Error_1409D5910 Init(const InstanceDesc_1409E9C20* pDesc);
    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the instance logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// pm_dx12::Instance::Init: loads Direct3D 12 and its entry points, and turns the debug layer on when asked to.
// 0x00000001409E9C20
Error_1409D5910 Instance_1409E9C20::Init(const InstanceDesc_1409E9C20* pDesc)
{
    tDebug = pDesc->tDebug;
    tCallbacks = pDesc->tCallbacks;
    nFlags = pDesc->nFlags;
    tPaths = pDesc->tPaths;
    if (pApi->nVendor == 3 || pApi->nVendor == 4)
        return Error_1409D5910(1);
    const char* szLibrary = pDesc->tPaths.szLibrary ? pDesc->tPaths.szLibrary : "d3d12.dll";
    hLibrary = LoadLibraryW(Widen_1409E9C20((wchar_t*)_alloca(strlen(szLibrary) * 2 + 2), szLibrary));
    if (!hLibrary)
    {
        hLibrary = LoadLibraryExW(L"d3d12.dll", nullptr, 0x800);
        if (!hLibrary)
            return sub_00000001409A2A10(2, "pm_dx12::Instance::Init", MakeError_1409D5910(GetLastError()), "LoadLibrary(%s) Failed", "d3d12.dll");
    }
    pfnCreateDevice = GetProcAddress(hLibrary, "D3D12CreateDevice");
    if (!pfnCreateDevice)
        return sub_00000001409A2A10(2, "pm_dx12::Instance::Init", MakeError_1409D5910(GetLastError()), "GetProcAddress(%s) Failed", "D3D12CreateDevice");
    pfnSerializeRootSignature = GetProcAddress(hLibrary, "D3D12SerializeRootSignature");
    pfnSerializeVersionedRootSignature = GetProcAddress(hLibrary, "D3D12SerializeVersionedRootSignature");
    if (!pfnSerializeRootSignature && !pfnSerializeVersionedRootSignature)
        return sub_00000001409A2A10(2, "pm_dx12::Instance::Init", MakeError_1409D5910(GetLastError()), "GetProcAddress(%s) Failed", "D3D12SerializeRootSignature");
    pfnEnableExperimentalFeatures = (PFN_D3D12_ENABLE_EXPERIMENTAL_FEATURES_1409E9C20)GetProcAddress(hLibrary, "D3D12EnableExperimentalFeatures");
    pfnGetDebugInterface = (PFN_D3D12_GET_DEBUG_INTERFACE_1409E9C20)GetProcAddress(hLibrary, "D3D12GetDebugInterface");
    ID3D12Debug_1409E9C20* pDebug;
    if (pfnGetDebugInterface && (pDesc->tDebug.nApiDebug || pDesc->tDebug.nGpuDebug) && pfnGetDebugInterface(g_000000014167CDF8, (void**)&pDebug) >= 0)
    {
        if ((unsigned int)pDesc->tDebug.nApiDebug >= 1)
            pDebug->EnableDebugLayer();
        if ((unsigned int)pDesc->tDebug.nGpuDebug >= 1)
        {
            if (pDesc->nFlags & 8)
                sub_00000001409A2A10(1, "pm_dx12::Instance::Init", Error_1409D5910(1), "Enabling GPU Validation with raytracing may display rendering issues on certain versions of Windows");
            ID3D12Debug1_1409E9C20* pDebug1;
            if (pDebug->QueryInterface(g_000000014167CE48, (void**)&pDebug1) >= 0)
            {
                pDebug1->SetEnableGPUBasedValidation(1);
                pDebug1->Release();
            }
        }
        pDebug->Release();
    }
    if (pDesc->tPaths.bExperimental)
        pfnEnableExperimentalFeatures(1, &g_000000014158F630, nullptr, nullptr);
    return Error_1409D5910(0);
}
