class ISettings_1412AC170
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void OnSuccess(void* pContext, void* pUserData);
    virtual void OnFailure(void* pContext, long long nError, const char* pszMessage);
};

struct Service_1412AC170
{
    char pad_0000[0x30];            // 0x00
    ISettings_1412AC170 settings;   // 0x30
};

struct Request_1412AC170
{
    char pad_0000[0x8];             // 0x00
    Service_1412AC170* pService;    // 0x08
    void* pContext;                 // 0x10
    void* pUserData;                // 0x18
};

struct Status_1412AC170
{
    int nCode;                      // 0x00
    int nDetail;                    // 0x04
};

static __forceinline bool IsOk(bool bNoError) { return bNoError; }

// Reports a finished server-setting request to its listener.
// 0x00000001412AC170
void sub_00000001412AC170(Request_1412AC170* pRequest, Status_1412AC170* pStatus)
{
    int nCode = pStatus->nCode;
    if (IsOk(nCode == 0 && pStatus->nDetail == 0))
    {
        pRequest->pService->settings.OnSuccess(pRequest->pContext, pRequest->pUserData);
    }
    else
    {
        pRequest->pService->settings.OnFailure(pRequest->pContext, ((long long)nCode << 32) + (unsigned int)pStatus->nDetail, "Failed to set server setting");
    }
}
