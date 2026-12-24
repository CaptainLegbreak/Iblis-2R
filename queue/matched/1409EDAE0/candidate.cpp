struct ErrorInfo_1409A68F0
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
    ErrorInfo_1409A68F0() {}
    ErrorInfo_1409A68F0(unsigned char code) : nCode(code), nCategory(0), hResult(0) {}
};

// The result for an HRESULT: the code by kind of failure, category 4, and the HRESULT itself.
inline void SetError_1409EDAE0(ErrorInfo_1409A68F0* pError, long hResult)
{
    switch (hResult)
    {
    case 0:
        pError->nCode = 0;
        pError->nCategory = 4;
        pError->hResult = hResult;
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

struct IDXGIAdapter;
struct ID3D11Device;
struct ID3D11DeviceContext;

// D3D11CreateDevice's signature.
typedef long (__stdcall* PFN_D3D11_CREATE_DEVICE_1409EDAE0)(IDXGIAdapter* pAdapter, int DriverType, void* Software,
    unsigned int Flags, const int* pFeatureLevels, unsigned int FeatureLevels, unsigned int SDKVersion,
    ID3D11Device** ppDevice, int* pFeatureLevel, ID3D11DeviceContext** ppImmediateContext);

struct Instance_1409EDAE0
{
    ErrorInfo_1409A68F0 CreateDevice(PFN_D3D11_CREATE_DEVICE_1409EDAE0 pfnCreate, void* pUnused, IDXGIAdapter* pAdapter,
        unsigned int nFlags, const int* pFeatureLevels, unsigned int nFeatureLevels, ID3D11Device** ppDevice,
        int* pFeatureLevel, ID3D11DeviceContext** ppContext);
};

// Creates the D3D11 device and immediate context on the adapter (driver type unknown, SDK version 7) and turns the
// result into an error result.
// 0x00000001409EDAE0
ErrorInfo_1409A68F0 Instance_1409EDAE0::CreateDevice(PFN_D3D11_CREATE_DEVICE_1409EDAE0 pfnCreate, void* pUnused,
    IDXGIAdapter* pAdapter, unsigned int nFlags, const int* pFeatureLevels, unsigned int nFeatureLevels,
    ID3D11Device** ppDevice, int* pFeatureLevel, ID3D11DeviceContext** ppContext)
{
    long hResult = pfnCreate(pAdapter, 0, nullptr, nFlags, pFeatureLevels, nFeatureLevels, 7, ppDevice, pFeatureLevel,
                             ppContext);
    ErrorInfo_1409A68F0 tError;
    SetError_1409EDAE0(&tError, hResult);
    return tError;
}
