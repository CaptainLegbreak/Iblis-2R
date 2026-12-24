#include <cstring>

struct D3D11_BUFFER_DESC_1409E4540
{
    unsigned int ByteWidth;             // 0x00
    int Usage;                          // 0x04
    unsigned int BindFlags;             // 0x08
    unsigned int CPUAccessFlags;        // 0x0C
    unsigned int MiscFlags;             // 0x10
    unsigned int StructureByteStride;   // 0x14
};

struct D3D11_MAPPED_SUBRESOURCE_1409E4540
{
    void* pData;                        // 0x00
    unsigned int RowPitch;              // 0x08
    unsigned int DepthPitch;            // 0x0C
};

struct ID3D11Buffer_1409E4540;

struct ID3D11Device_1409E4540
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual long CreateBuffer(const D3D11_BUFFER_DESC_1409E4540* pDesc, const void* pInitialData, ID3D11Buffer_1409E4540** ppBuffer);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual long GetDeviceRemovedReason();
};

struct ID3D11DeviceContext_1409E4540
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual long Map(ID3D11Buffer_1409E4540* pResource, unsigned int nSubresource, int nMapType, unsigned int nMapFlags, D3D11_MAPPED_SUBRESOURCE_1409E4540* pMapped);
    virtual void Unmap(ID3D11Buffer_1409E4540* pResource, unsigned int nSubresource);
};

struct Device_1409E4540
{
    char unk0x00[0x58];
    ID3D11Device_1409E4540* pDevice;            // 0x58
    char unk0x60[0x80 - 0x60];
    ID3D11DeviceContext_1409E4540* pContext;    // 0x80
};

struct UploadBuffer_1409E4540
{
    char unk0x00[0x08];
    ID3D11Buffer_1409E4540* pStatic;            // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned int nSize;                         // 0x14
    char* pData;                                // 0x18
    ID3D11Buffer_1409E4540* aBuffers[5];        // 0x20
};

struct Error_1409E4540
{
    char nCode;                                 // 0x00
    char nCategory;                             // 0x01
    long hResult;                               // 0x04
};

inline void SetError_1409E4540(Error_1409E4540* pError, long hResult)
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

struct CmdQueue_1409E4540
{
    char unk0x00[0x40];
    Device_1409E4540* pDevice;                  // 0x40

    ID3D11Buffer_1409E4540* Upload(UploadBuffer_1409E4540* pBuffer, unsigned int nSlot, unsigned int nOffset, unsigned int nSize);
    Error_1409E4540 sub_00000001409A2A10(int nSeverity, const char* szFunction, Error_1409E4540 tError, const char* szFormat, ...);   // 0x00000001409A2A10
    // iblis: differs this queue logs through it; the severity is an int (r8d = 2 at the call) and the value is an error code
};

// Makes the D3D11 buffer for one slot of an upload buffer on first use, then copies the requested byte range into it
// through a no-overwrite map.
// 0x00000001409E4540
ID3D11Buffer_1409E4540* CmdQueue_1409E4540::Upload(UploadBuffer_1409E4540* pBuffer, unsigned int nSlot, unsigned int nOffset, unsigned int nSize)
{
    if (!pBuffer)
    {
        return nullptr;
    }

    if (!pBuffer->pData)
    {
        return pBuffer->pStatic;
    }

    ID3D11Buffer_1409E4540** ppBuffer = &pBuffer->aBuffers[nSlot];
    if (!*ppBuffer)
    {
        unsigned int nBindFlags = 0;
        unsigned int nMiscFlags = 0;
        switch (nSlot)
        {
        case 0:
            nBindFlags = 1;
            break;
        case 1:
            nBindFlags = 2;
            break;
        case 2:
            nBindFlags = 1;
            break;
        case 3:
            nMiscFlags = 0x10;
            break;
        case 4:
            nBindFlags = 4;
            break;
        }

        D3D11_BUFFER_DESC_1409E4540 tDesc;
        tDesc.ByteWidth = pBuffer->nSize;
        tDesc.MiscFlags = nMiscFlags;
        tDesc.StructureByteStride = 0;
        tDesc.Usage = 2;
        tDesc.BindFlags = nBindFlags;
        tDesc.CPUAccessFlags = 0x10000;

        long hResult = pDevice->pDevice->CreateBuffer(&tDesc, nullptr, ppBuffer);
        if (hResult < 0)
        {
            long hReason = hResult;
            if (hReason == (long)0x887A0005)
            {
                hReason = pDevice->pDevice->GetDeviceRemovedReason();
            }

            Error_1409E4540 tError;
            SetError_1409E4540(&tError, hReason);
            sub_00000001409A2A10(2, "pm_dx11::CmdQueueImpl<struct pm_dx11::ComputeCmdQueueTraits>::Upload", tError, "CreateBuffer Failed");
        }
    }

    if (*ppBuffer)
    {
        ID3D11DeviceContext_1409E4540* pContext = pDevice->pContext;
        D3D11_MAPPED_SUBRESOURCE_1409E4540 tMapped;
        if (pContext->Map(*ppBuffer, 0, 5, 0, &tMapped) >= 0)
        {
            memcpy((char*)tMapped.pData + nOffset, pBuffer->pData + nOffset, nSize);
            pContext->Unmap(*ppBuffer, 0);
        }
    }

    return *ppBuffer;
}
