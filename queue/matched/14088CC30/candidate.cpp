typedef void* Handle_14088CC30;

struct ViewDesc_14088CC30
{
    unsigned char nType;                    // 0x00
    unsigned int nCount;                    // 0x04
    void* p08;                              // 0x08 (not set here; the 16-byte size shows in the frame)
};

struct BufferDesc_14088CC30
{
    unsigned char nKind;                    // 0x00
    unsigned int nFlags;                    // 0x04
    unsigned int n08;                       // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int n10;                       // 0x10
    void* p18;                              // 0x18 (not set here; a pointer member is why the original has no stack cookie)
};

struct Device_14088CC30
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void CreateBuffer(Handle_14088CC30* pResult, const BufferDesc_14088CC30* pDesc, unsigned char nUsage, void* pOut);
};

struct DeviceVtbl_14088CC30
{
    char aSlots[0x2D0];
    void (*pfnCreateView)(Device_14088CC30* pDevice, Handle_14088CC30* pResult, const ViewDesc_14088CC30* pDesc, void* pOut);
};

struct Context_14088CC30
{
    char unk0x00[0x10];
    Device_14088CC30* pDevice;              // 0x10
};

struct Object_14088CC30
{
    Context_14088CC30* pContext;            // 0x00
    unsigned char nType;                    // 0x08
    char unk0x09[0x10 - 0x09];
    void* pView;                            // 0x10
    void* pBuffer;                          // 0x18

    void Create(unsigned int nCount);
};

// 0x000000014088CC30
void Object_14088CC30::Create(unsigned int nCount)
{
    if (!nCount)
        return;
    Handle_14088CC30 tResult;
    ViewDesc_14088CC30 tView;
    tView.nType = nType;
    tView.nCount = nCount;
    Device_14088CC30* pDevice = pContext->pDevice;
    (*(DeviceVtbl_14088CC30**)pDevice)->pfnCreateView(pDevice, &tResult, &tView, &pView);

    BufferDesc_14088CC30 tBuffer;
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
