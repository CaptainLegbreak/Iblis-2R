struct Renderer_140A2C4A0
{
    void** pVtbl;
};

typedef void (*ExecuteIndirectFn_140A2C4A0)(
    Renderer_140A2C4A0* pRenderer,
    void* pCommandSignature,
    unsigned int nMaxCommandCount,
    void* pArgumentBuffer,
    unsigned long long nArgumentBufferOffset,
    void* pCountBuffer,
    unsigned long long nCountBufferOffset);

struct Device_140A2C4A0
{
    unsigned char pad00[0xAD8];
    void* pCommandSignature;
};

struct Buffer_140A2C4A0
{
    void* pPad00;
    void* pResource;
};

struct BufHandle_140A2C4A0
{
    Buffer_140A2C4A0* p;
};

struct Owner_140A38AC0
{
    unsigned char pad00[0x28];
    Device_140A2C4A0* pDevice;
    Renderer_140A2C4A0* pRenderer;
};

void sub_0000000140A38AC0(Owner_140A38AC0* pThis);   // 0x0000000140A38AC0

// 0x0000000140A2C4A0
int sub_0000000140A2C4A0(
    Owner_140A38AC0* pThis,
    BufHandle_140A2C4A0 hArgBuffer,
    unsigned int nArgOffset,
    unsigned int nMaxCount,
    BufHandle_140A2C4A0 hCountBuffer,
    unsigned int nCountOffset)
{
    sub_0000000140A38AC0(pThis);
    void* pSig = pThis->pDevice->pCommandSignature;
    void* pCountRes = hCountBuffer.p ? hCountBuffer.p->pResource : nullptr;
    Renderer_140A2C4A0* pCmd = pThis->pRenderer;
    ((ExecuteIndirectFn_140A2C4A0)pCmd->pVtbl[0x1D8 / 8])(
        pCmd,
        pSig,
        nMaxCount,
        hArgBuffer.p->pResource,
        nArgOffset,
        pCountRes,
        nCountOffset);
    return -1;
}
