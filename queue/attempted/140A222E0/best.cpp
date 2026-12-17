struct D3DDevice_140A222E0
{
    void** pVtbl;                           // slot 37 (0x128): ID3D11Device::GetDeviceRemovedReason
};

struct Result_140A222E0
{
    int nCode;                   // 0x00
    int hResult;                            // 0x04

    Result_140A222E0(int nCodeIn, int hResultIn) : nCode(nCodeIn), hResult(hResultIn) {}
};

typedef long (__stdcall* GetDeviceRemovedReason_140A222E0)(D3DDevice_140A222E0* pThis);

struct Renderer_140A222E0
{
    char pad0[0x68];
    D3DDevice_140A222E0* pDevice;           // 0x68

    Result_140A222E0 sub_0000000140A222E0(int hResult);
};

// Classifies a graphics API result: 0x400 success, 0x402 out of memory, 0x403 device lost (removed, hung, reset or
// driver error; a removal is resolved to its reason first), 0x401 anything else.
// 0x0000000140A222E0
Result_140A222E0 Renderer_140A222E0::sub_0000000140A222E0(int hResult)
{
    if (hResult == (int)0x887A0005)
        hResult = ((GetDeviceRemovedReason_140A222E0)pDevice->pVtbl[37])(pDevice);
    int nCode;
    switch (hResult)
    {
    case 0:
        nCode = 0x400;
        break;
    case (int)0x8007000E:
        nCode = 0x402;
        break;
    case (int)0x887A0001:
    case (int)0x887A0005:
    case (int)0x887A0006:
    case (int)0x887A0007:
    case (int)0x887A0020:
        nCode = 0x403;
        break;
    default:
        nCode = 0x401;
        break;
    }
    return Result_140A222E0(nCode, hResult);
}
