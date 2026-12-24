struct D3DDevice_1409AF6D0
{
    void** pVtbl;                           // slot 37 (0x128): ID3D11Device::GetDeviceRemovedReason
};

struct Result_1409AF6D0
{
    unsigned char nKind;                    // 0x00: 0 success, 1 failure, 2 out of memory, 3 device lost
    unsigned char nSource;                  // 0x01: 4, the graphics device
    int hResult;                            // 0x04

    Result_1409AF6D0(unsigned char nKindIn, int hResultIn) : nKind(nKindIn), nSource(4), hResult(hResultIn) {}
};

typedef long (__stdcall* GetDeviceRemovedReason_1409AF6D0)(D3DDevice_1409AF6D0* pThis);

struct Renderer_1409AF6D0
{
    char pad0[0x68];
    D3DDevice_1409AF6D0* pDevice;           // 0x68

    Result_1409AF6D0 sub_00000001409AF6D0(int hResult);
};

// Classifies a graphics API result: 0x400 success, 0x402 out of memory, 0x403 device lost (removed, hung, reset or
// driver error; a removal is resolved to its reason first), 0x401 anything else.
// 0x00000001409AF6D0
Result_1409AF6D0 Renderer_1409AF6D0::sub_00000001409AF6D0(int hResult)
{
    // non-original: a lambda around the body; the original probably inlined a helper here
    return [&]() -> Result_1409AF6D0
    {
        if (hResult == (int)0x887A0005)
            hResult = ((GetDeviceRemovedReason_1409AF6D0)pDevice->pVtbl[37])(pDevice);
        switch (hResult)
        {
        case 0:
            return Result_1409AF6D0(0, hResult);
        case (int)0x8007000E:
            return Result_1409AF6D0(2, hResult);
        case (int)0x887A0001:
        case (int)0x887A0005:
        case (int)0x887A0006:
        case (int)0x887A0007:
        case (int)0x887A0020:
            return Result_1409AF6D0(3, hResult);
        default:
            return Result_1409AF6D0(1, hResult);
        }
    }();
}
