typedef void* Handle_1408FE1D0;

struct ViewDesc_1408FE1D0
{
    unsigned char nType;                    // 0x00
    unsigned int nCount;                    // 0x04
    void* p08;                              // 0x08 (not set here; the 16-byte size shows in the frame)
};

struct BufferDesc_1408FE1D0
{
    unsigned char nKind;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned int n08;                       // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int n10;                       // 0x10
    void* p18;                              // 0x18 (not set here; a pointer member is why the original has no stack cookie)
};

struct Device_1408FE1D0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void CreateBuffer(Handle_1408FE1D0* pResult, const BufferDesc_1408FE1D0* pDesc, unsigned char nUsage, void* pOut);
};

struct DeviceVtbl_1408FE1D0
{
    char aSlots[0x2D0];
    void (*pfnCreateView)(Device_1408FE1D0* pDevice, Handle_1408FE1D0* pResult, const ViewDesc_1408FE1D0* pDesc, void* pOut);
};

struct Context_1408FE1D0
{
    char unk0x00[0x10];
    Device_1408FE1D0* pDevice;              // 0x10
};

struct Object_1408FE1D0
{
    Context_1408FE1D0* pContext;            // 0x00
    unsigned char nType;                    // 0x08
    char unk0x09[0x10 - 0x09];
    void* pView;                            // 0x10
    void* pBuffer;                          // 0x18

    void Create(unsigned int nCount);
};

// 0x00000001408FE1D0
void Object_1408FE1D0::Create(unsigned int nCount)
{
    if (!nCount)
        return;
    Handle_1408FE1D0 tResult;
    ViewDesc_1408FE1D0 tView;
    tView.nType = nType;
    tView.nCount = nCount;
    Device_1408FE1D0* pDevice = pContext->pDevice;
    (*(DeviceVtbl_1408FE1D0**)pDevice)->pfnCreateView(pDevice, &tResult, &tView, &pView);

    BufferDesc_1408FE1D0 tBuffer;
    tBuffer.n08 = 0;
    tBuffer.n10 = 0;
    unsigned int nStride;
    switch (nType)
    {
    case 1:
        nStride = 0x10;
        break;
    case 2:
        nStride = 0xB0;
        break;
    default:
        nStride = 0;
        break;
    }
    tBuffer.nKind = 1;
    tBuffer.nFlags = 0x800;
    tBuffer.nSize = nStride * nCount;
    pContext->pDevice->CreateBuffer(&tResult, &tBuffer, 0xB, &pBuffer);
}
