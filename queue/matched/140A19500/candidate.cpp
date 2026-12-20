// pm_dxgi::Instance::Present: presents the swap chain, allowing tearing when the instance supports it, and turns a
// failure into an error result.
struct ErrorInfo_140A19500
{
    unsigned char nCode;
    unsigned char nCategory;
    long hResult;
    ErrorInfo_140A19500() {}
    ErrorInfo_140A19500(unsigned char code) : nCode(code), nCategory(0), hResult(0) {}
};

struct SwapChain_140A19500
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual long Present(unsigned int nSyncInterval, unsigned int nFlags);   // 0x40
};

struct PresentInfo_140A19500
{
    SwapChain_140A19500* pSwapChain;   // 0x00
    unsigned char pad08[0x38 - 0x08];
    bool bFullscreen;                  // 0x38
    bool bAllowTearing;                // 0x39
    unsigned char pad3A[0x50 - 0x3A];
    unsigned int nSyncInterval;        // 0x50
};

__forceinline void SetError_140A19500(ErrorInfo_140A19500* pError, long hResult)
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

struct Instance_140A19500
{
    unsigned char pad00[0x80];
    bool bTearingSupported;   // 0x80

    ErrorInfo_140A19500 sub_0000000140A15620(int nSeverity, const char* szFunction, ErrorInfo_140A19500 tError, const char* szFormat, ...);   // 0x0000000140A15620
    // iblis: differs the instance logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
    ErrorInfo_140A19500 Present(PresentInfo_140A19500* pInfo);
};

// 0x0000000140A19500
ErrorInfo_140A19500 Instance_140A19500::Present(PresentInfo_140A19500* pInfo)
{
    unsigned int nFlags = 0;
    if (bTearingSupported && pInfo->nSyncInterval == 0 && !pInfo->bFullscreen && pInfo->bAllowTearing)
        nFlags = 0x200;
    long hResult;
    __try
    {
        hResult = pInfo->pSwapChain->Present(pInfo->nSyncInterval, nFlags);
    }
    __except (1)
    {
        return ErrorInfo_140A19500(4);
    }
    if (hResult < 0)
    {
        ErrorInfo_140A19500 tError;
        SetError_140A19500(&tError, hResult);
        return sub_0000000140A15620(2, "pm_dxgi::Instance::Present", tError, "Present Failed");
    }
    return ErrorInfo_140A19500(0);
}
