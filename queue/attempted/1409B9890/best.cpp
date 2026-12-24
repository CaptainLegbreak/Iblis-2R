struct Renderer_1409B9890
{
    void** pVtbl;
};

typedef void (*ExecuteIndirectFn_1409B9890)(
    Renderer_1409B9890* pRenderer,
    void* pCommandSignature,
    unsigned int nMaxCommandCount,
    void* pArgumentBuffer,
    unsigned long long nArgumentBufferOffset,
    void* pCountBuffer,
    unsigned long long nCountBufferOffset);

struct Device_1409B9890
{
    unsigned char pad00[0xAD8];
    void* pCommandSignature;
};

struct Buffer_1409B9890
{
    void* pPad00;
    void* pResource;
};

struct BufHandle_1409B9890
{
    Buffer_1409B9890* p;
};

struct Owner_1409C5DD0
{
    unsigned char pad00[0x28];
    Device_1409B9890* pDevice;
    Renderer_1409B9890* pRenderer;
};

void sub_00000001409C5DD0(Owner_1409C5DD0* pThis);   // 0x00000001409C5DD0

// 0x00000001409B9890
int sub_00000001409B9890(
    Owner_1409C5DD0* pThis,
    BufHandle_1409B9890 hArgBuffer,
    unsigned int nArgOffset,
    unsigned int nMaxCount,
    BufHandle_1409B9890 hCountBuffer,
    unsigned int nCountOffset)
{
    sub_00000001409C5DD0(pThis);
    void* pSig = pThis->pDevice->pCommandSignature;
    void* pCountRes = hCountBuffer.p ? hCountBuffer.p->pResource : nullptr;
    Renderer_1409B9890* pCmd = pThis->pRenderer;
    ((ExecuteIndirectFn_1409B9890)pCmd->pVtbl[0x1D8 / 8])(
        pCmd,
        pSig,
        nMaxCount,
        hArgBuffer.p->pResource,
        nArgOffset,
        pCountRes,
        nCountOffset);
    return -1;
}
