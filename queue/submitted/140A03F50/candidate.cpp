struct sub_0000000140A03F50_Device;
struct sub_0000000140A03F50_Request;

struct sub_0000000140A03F50_Funcs
{
    unsigned char pad0[0xD8];
    int (*pSubmit)(sub_0000000140A03F50_Device* pDevice, int nValue, void* pData);
};

struct sub_0000000140A03F50_Device
{
    unsigned char pad0[8];
    unsigned char nFlags;
    unsigned char pad9[0x2C7];
    sub_0000000140A03F50_Funcs* pFuncs;
};

struct sub_0000000140A03F50_Request
{
    sub_0000000140A03F50_Device* pDevice;
    unsigned char pad8[0x10];
    unsigned char data[0x74];
    int nValue;
};

void sub_00000001409D7DC0(sub_0000000140A03F50_Device* pDevice); // 0x00000001409D7DC0
void sub_0000000140A13D10(sub_0000000140A03F50_Request* pRequest, int nState); // 0x0000000140A13D10

// 0x0000000140A03F50
int sub_0000000140A03F50(sub_0000000140A03F50_Request* pRequest, int nValue)
{
    sub_0000000140A03F50_Device* pDevice = pRequest->pDevice;
    pRequest->nValue = nValue;
    if (pDevice->nFlags & 1)
    {
        sub_00000001409D7DC0(pDevice);
        sub_0000000140A13D10(pRequest, 0);
        return 0;
    }
    int nResult = pDevice->pFuncs->pSubmit(pDevice, nValue, pRequest->data);
    if (nResult)
        pRequest->nValue = -1;
    return nResult;
}
