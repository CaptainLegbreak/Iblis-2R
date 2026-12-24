struct ErrorInfo_140A19500
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
    ErrorInfo_140A19500() {}
    ErrorInfo_140A19500(unsigned char code) : nCode(code), nCategory(0), hResult(0) {}
};

// The result for an HRESULT: the code by kind of failure, category 4, and the HRESULT itself.
inline void SetError_140A60A00(ErrorInfo_140A19500* pError, long hResult)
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

struct Source_140A60A00;
extern const char g_000000014176A8F0[];   // 0x000000014176A8F0
// Fetches an object of the interface with the given id, as IDXGISwapChain::GetBuffer does.
typedef long (__stdcall* PFN_GET_140A60A00)(Source_140A60A00* pSource, unsigned int nIndex, const void* pId, void** ppObject);
struct Holder_140A60A00
{
    char pad000[0xE0];
    Source_140A60A00* pSource;              // 0xE0
};
struct Instance_140A60A00
{
    ErrorInfo_140A19500 Get(PFN_GET_140A60A00 pfnGet, void* pUnused, Holder_140A60A00* pHolder, unsigned int nIndex, void** ppObject);
};
// Fetches the object and turns the result into an error result.
// 0x0000000140A60A00
ErrorInfo_140A19500 Instance_140A60A00::Get(PFN_GET_140A60A00 pfnGet, void* pUnused, Holder_140A60A00* pHolder,
    unsigned int nIndex, void** ppObject)
{
    Source_140A60A00* pSource = pHolder->pSource;
    long hResult = pfnGet(pSource, nIndex, g_000000014176A8F0, ppObject);
    ErrorInfo_140A19500 tError;
    SetError_140A60A00(&tError, hResult);
    return tError;
}
