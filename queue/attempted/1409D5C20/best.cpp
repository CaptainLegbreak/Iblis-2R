// pm_dx11::CmdQueueImpl<CmdQueueTraits>::Init: takes the queue's settings, makes its event query and, on an immediate
// device, ends it at once, then picks up the device's context, its second context and the timing object, and lets the
// Aftermath hook register the queue (logging a 0xBAD0xxxx failure).
struct D3D11_QUERY_DESC_1409D5C20
{
    int Query;                                  // 0x00
    unsigned int MiscFlags;                     // 0x04
};
struct ID3D11Query_1409D5C20;
struct ID3D11Device_1409D5C20
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual long CreateQuery(const D3D11_QUERY_DESC_1409D5C20* pDesc, ID3D11Query_1409D5C20** ppQuery);   // 0xC0
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38();
    virtual long GetDeviceRemovedReason();      // 0x138
};
struct ID3D11DeviceContext_1409D5C20
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void End(ID3D11Query_1409D5C20* pAsync);   // 0xE0
};
struct sub_00000001409A2A10Strc;
void sub_00000001409EC130(sub_00000001409A2A10Strc* p, unsigned result);   // 0x00000001409EC130

struct Device_1409D5C20
{
    char unk000[0x58];
    ID3D11Device_1409D5C20* pDevice;            // 0x058
    char unk060[0x20];
    ID3D11DeviceContext_1409D5C20* pContext;    // 0x080
    void* pContext2;                            // 0x088
    char unk090[8];
    void* pAllocator;                           // 0x098
    char unk0A0[0x1E0];
    void* pTiming;                              // 0x280
    char unk288[0x70];
    unsigned int (*pfnRegister)(ID3D11DeviceContext_1409D5C20* pContext, void* pHandle);   // 0x2F8
    char unk300[0x110];
    char aErrors[0x98];                         // 0x410
    void* pAftermath;                           // 0x4A8
    char unk4B0[0x28];
    bool bDeferred;                             // 0x4D8
};

struct Error_1409E4140
{
    char nCode;                                 // 0x00
    char nCategory;                             // 0x01
    long hResult;                               // 0x04

    Error_1409E4140() {}
    explicit Error_1409E4140(int n) : nCode((char)n), nCategory(0), hResult(0) {}
};
inline void SetError_1409D5C20(Error_1409E4140* pError, long hResult)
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

inline Error_1409E4140 MakeError_1409D5C20(long hResult)
{
    Error_1409E4140 tError;
    SetError_1409D5C20(&tError, hResult);
    return tError;
}

struct QueueDesc_1409D5C20
{
    int nType;                                  // 0x00
};

struct CmdQueue_1409D5C20
{
    char unk0x00[0x20];
    ID3D11DeviceContext_1409D5C20* pContext;    // 0x20
    void* pContext2;                            // 0x28
    void* pTiming;                              // 0x30
    int nType;                                  // 0x38
    Device_1409D5C20* pDevice;                  // 0x40
    void* pAllocator;                           // 0x48
    char unk0x50[8];
    ID3D11Query_1409D5C20* pQuery;              // 0x58
    char unk0x60[0x38];
    void* hAftermath;                           // 0x98

    Error_1409E4140 Init(const QueueDesc_1409D5C20& rDesc);
    Error_1409E4140 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409E4140 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs this queue logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// 0x00000001409D5C20
Error_1409E4140 CmdQueue_1409D5C20::Init(const QueueDesc_1409D5C20& rDesc)
{
    nType = rDesc.nType;
    pAllocator = pDevice->pAllocator;
    D3D11_QUERY_DESC_1409D5C20 tDesc;
    *(unsigned long long*)&tDesc = 0;
    long hResult = pDevice->pDevice->CreateQuery(&tDesc, &pQuery);
    if (hResult < 0)
    {
        long hReason = hResult;
        if (hReason == (long)0x887A0005)
            hReason = pDevice->pDevice->GetDeviceRemovedReason();
        Error_1409E4140 tResult = sub_00000001409A2A10(2, "pm_dx11::CmdQueueImpl<struct pm_dx11::CmdQueueTraits>::Init", MakeError_1409D5C20(hReason), "CreateQuery Failed");
        if (tResult.nCode)
            return tResult;
    }
    else if (!pDevice->bDeferred)
    {
        pDevice->pContext->End(pQuery);
        Device_1409D5C20* pDev = pDevice;
        pContext = pDev->pContext;
        pContext2 = pDev->pContext2;
        pTiming = pDev->pTiming;
        if (pDev->pAftermath)
        {
            unsigned int (*pfnRegister)(ID3D11DeviceContext_1409D5C20*, void*) = pDev->pfnRegister;
            const unsigned int nResult = pfnRegister(pContext, &hAftermath);
            if ((nResult & 0xFFF00000) == 0xBAD00000)
                sub_00000001409EC130((sub_00000001409A2A10Strc*)pDev->aErrors, nResult);
        }
    }
    return Error_1409E4140(0);
}
