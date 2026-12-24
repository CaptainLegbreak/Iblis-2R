// pm_dx11::Device::Map: a buffer that is kept mapped gives its pointer at the offset; otherwise the buffer is mapped on
// the immediate context under the device's lock (read for staging, discard for a dynamic constant buffer or shader
// view where the device can't map those without overwrite, no-overwrite for the rest). A partial discard map, or a
// failure, is reported and gives no pointer.
typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK, *PSRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(PSRWLOCK SRWLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(PSRWLOCK SRWLock);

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

struct D3D11_MAPPED_SUBRESOURCE_1409D0570
{
    void* pData;
    unsigned int RowPitch;
    unsigned int DepthPitch;
};

struct ID3D11Resource_1409D0570;

struct ID3D11DeviceContext_1409D0570
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13();
    virtual long Map(ID3D11Resource_1409D0570* pResource, unsigned int Subresource, int MapType, unsigned int MapFlags, D3D11_MAPPED_SUBRESOURCE_1409D0570* pMapped);   // 0x70
};

struct ID3D11Device_1409D0570
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38();
    virtual long GetDeviceRemovedReason();   // 0x138
};

struct Buffer_1409D0570
{
    char pad000[0x08];
    ID3D11Resource_1409D0570* pResource;    // 0x08
    union
    {
        unsigned char nUsage : 2;           // 0x10
        unsigned int nFlags;                // 0x10
    };
    unsigned int nSize;                     // 0x14
    char* pMapped;                          // 0x18: set when the buffer stays mapped
};

struct Worker_00000001409D43A0
{
    void WaitAll();   // 0x00000001409D43A0
};

struct Device_1409D0570
{
    char pad000[0x30];
    SRWLOCK tLock;                          // 0x030
    char pad038[0x58 - 0x38];
    ID3D11Device_1409D0570* pDevice;        // 0x058
    char pad060[0x80 - 0x60];
    ID3D11DeviceContext_1409D0570* pContext;   // 0x080
    char pad088[0x4B0 - 0x88];
    bool bNoOverwriteConstant;              // 0x4B0
    bool bNoOverwriteShaderView;            // 0x4B1
    char pad4B2[0x4D8 - 0x4B2];
    bool bThreaded;                         // 0x4D8

    Error_1409D5910 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409D5910 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs the device logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
    void* Map(Buffer_1409D0570* pBuffer, unsigned int nOffset, unsigned int nSize);
};

struct Lock_1409D0570
{
    PSRWLOCK p;
    Lock_1409D0570(PSRWLOCK pLock) : p(pLock) { AcquireSRWLockExclusive(p); }
    ~Lock_1409D0570() { ReleaseSRWLockExclusive(p); }
};

// 0x00000001409D0570
void* Device_1409D0570::Map(Buffer_1409D0570* pBuffer, unsigned int nOffset, unsigned int nSize)
{
    if (pBuffer->pMapped)
        return pBuffer->pMapped + nOffset;
    int nMapType = pBuffer->nUsage == 1 ? 1 : 5;
    const unsigned int nFlags = pBuffer->nFlags;
    if (pBuffer->nUsage != 1)
    {
        if ((!bNoOverwriteConstant && (nFlags & 0x800)) || (!bNoOverwriteShaderView && (nFlags & 0x10)))
        {
            if (nOffset != 0 || (nSize != pBuffer->nSize && nSize != 0))
            {
                sub_00000001409A2A10(2, "pm_dx11::Device::Map", Error_1409D5910(1), "Partial map of constant buffer/srv requires mapNoOverwriteOnDynamicConstantBuffer/mapNoOverwriteOnDynamicBufferSRV");
                return nullptr;
            }
            nMapType = 4;
        }
    }
    if (bThreaded)
        ((Worker_00000001409D43A0*)this)->WaitAll();
    Lock_1409D0570 tGuard(&tLock);
    void* pResult = nullptr;
    D3D11_MAPPED_SUBRESOURCE_1409D0570 tMapped;
    const long hMap = pContext->Map(pBuffer->pResource, 0, nMapType, 0, &tMapped);
    if (hMap >= 0)
        pResult = (char*)tMapped.pData + nOffset;
    else
    {
        if (bThreaded)
            ReleaseSRWLockExclusive(&tLock);
        long hResult = hMap;
        if (hResult == (long)0x887A0005)
            hResult = pDevice->GetDeviceRemovedReason();
        sub_00000001409A2A10(2, "pm_dx11::Device::Map", MakeError_1409D5910(hResult), "Map Failed");
    }
    return pResult;
}
