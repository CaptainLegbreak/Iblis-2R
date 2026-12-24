struct ErrorInfo_1409A68F0
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
    ErrorInfo_1409A68F0() {}
    ErrorInfo_1409A68F0(unsigned char code) : nCode(code), nCategory(0), hResult(0) {}
};

// The result for an HRESULT: the code by kind of failure, category 4, and the HRESULT itself.
inline void SetError_1409EDCC0(ErrorInfo_1409A68F0* pError, long hResult)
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

struct Source_1409EDCC0;
extern const char g_000000014167D6D0[];   // 0x000000014167D6D0
// Fetches an object of the interface with the given id, as IDXGISwapChain::GetBuffer does.
typedef long (__stdcall* PFN_GET_1409EDCC0)(Source_1409EDCC0* pSource, unsigned int nIndex, const void* pId, void** ppObject);
struct Holder_1409EDCC0
{
    char pad000[0xE0];
    Source_1409EDCC0* pSource;              // 0xE0
};
struct Instance_1409EDCC0
{
    ErrorInfo_1409A68F0 Get(PFN_GET_1409EDCC0 pfnGet, void* pUnused, Holder_1409EDCC0* pHolder, unsigned int nIndex, void** ppObject);
};
// Fetches the object and turns the result into an error result.
// 0x00000001409EDCC0
ErrorInfo_1409A68F0 Instance_1409EDCC0::Get(PFN_GET_1409EDCC0 pfnGet, void* pUnused, Holder_1409EDCC0* pHolder,
    unsigned int nIndex, void** ppObject)
{
    Source_1409EDCC0* pSource = pHolder->pSource;
    long hResult = pfnGet(pSource, nIndex, g_000000014167D6D0, ppObject);
    ErrorInfo_1409A68F0 tError;
    SetError_1409EDCC0(&tError, hResult);
    return tError;
}
