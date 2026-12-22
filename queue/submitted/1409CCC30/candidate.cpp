struct HeapInfo_1409CCC30
{
    unsigned long long nSize;               // 0x00
    unsigned int nNodeMask;                 // 0x08
};

struct alignas(16) Range_1409CCC30
{
    void* p0;
    void* p8;
};

struct GpuAllocator_1409CCC30;
struct GpuAllocatorVtbl_1409CCC30
{
    void* pSlot00;
    void* (*Allocate)(GpuAllocator_1409CCC30* pThis, const HeapInfo_1409CCC30* pInfo, void* pPool);   // 0x08
    void* pSlot10;
    void* (*GetHeap)(GpuAllocator_1409CCC30* pThis, Range_1409CCC30* pOut, void* pAllocation);       // 0x18
};
struct GpuAllocator_1409CCC30
{
    GpuAllocatorVtbl_1409CCC30* pVtbl;
};
extern void* g_0000000141DEAF30;   // 0x0000000141DEAF30
#define g_pAllocator_1409CCC30 ((GpuAllocator_1409CCC30*)g_0000000141DEAF30)

struct BufferDesc_1409CCC30
{
    unsigned char nType;                    // 0x00
    unsigned int nFormat;                   // 0x04
    unsigned int nFlags;                    // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10

    BufferDesc_1409CCC30() {}
};

struct ViewDesc_1409CCC30
{
    void* pResource;                        // 0x00
    unsigned char bEnabled;                 // 0x08
    unsigned int nFirst;                    // 0x0C
    unsigned int nCount;                    // 0x10
    unsigned char nMask;                    // 0x14
};

struct Adapter_1409CCC30
{
    char pad000[0x154];
    unsigned int nNodeMask;                 // 0x154
};

struct Device_1409CCC30;
struct DeviceVtbl_1409CCC30
{
    void* pSlot00;
    void (*CreatePlaced)(Device_1409CCC30* pThis, void** ppResource, void* pHeap, const BufferDesc_1409CCC30* pDesc, bool bFlag, void* pName);   // 0x08
};
class Device_1409CCC30
{
public:
    virtual void Slot00();
    virtual void CreatePlacedV(void** ppResource, void* pHeap, const BufferDesc_1409CCC30* pDesc, bool bFlag, void* pName);   // 0x08
    virtual void CreateCommitted(void** ppResource, const BufferDesc_1409CCC30* pDesc, void* pData, void* pName);           // 0x10
    virtual void CreateView(void** ppResource, const ViewDesc_1409CCC30* pDesc, void* pHandle);                            // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70();
    virtual Adapter_1409CCC30* GetAdapter();                                                                                // 0x78
};

struct Context_1409CCC30
{
    char pad00[0x10];
    Device_1409CCC30* pDevice;              // 0x10
};

struct Renderer_1409CCC30
{
    void* pVtbl;                            // 0x00
    Context_1409CCC30* pContext;            // 0x08
};

// 0x00000001409CCC30
void sub_00000001409CCC30(Renderer_1409CCC30* pThis, void** ppName, void* pHandle, void* pUnused, void** ppAllocation, void** ppPool)
{
    void* pResource;
    BufferDesc_1409CCC30 tDesc;
    ViewDesc_1409CCC30 tView;
    Range_1409CCC30 tHeap;
    HeapInfo_1409CCC30 tInfo;
    tDesc.nFormat = 0xA20;
    tDesc.nFlags = 0;
    tDesc.nType = 2;
    void* pPool = *ppPool;
    tDesc.nStride = 0x20;
    tDesc.nSize = 0x13C0;
    if (g_0000000141DEAF30)
    {
        GpuAllocatorVtbl_1409CCC30* pAllocatorVtbl = g_pAllocator_1409CCC30->pVtbl;
        tInfo.nSize = 0x13C0;
        auto pfnAllocate = pAllocatorVtbl->Allocate;
        tInfo.nNodeMask = pThis->pContext->pDevice->GetAdapter()->nNodeMask;
        void* pAllocation = pfnAllocate(g_pAllocator_1409CCC30, &tInfo, pPool);
        *ppAllocation = pAllocation;
        Device_1409CCC30* pDevice = pThis->pContext->pDevice;
        auto pfnCreatePlaced = (*(DeviceVtbl_1409CCC30**)pDevice)->CreatePlaced;
        auto pfnGetHeap = g_pAllocator_1409CCC30->pVtbl->GetHeap;
        void* pHeap = pfnGetHeap(g_pAllocator_1409CCC30, &tHeap, pAllocation);
        pfnCreatePlaced(pDevice, &pResource, pHeap, &tDesc, false, ppName);
    }
    else
    {
        pThis->pContext->pDevice->CreateCommitted(&pResource, &tDesc, nullptr, ppName);
    }
    tView.pResource = *ppName;
    tView.nMask = 0x88;
    tView.bEnabled = 1;
    tView.nCount = 0x9E;
    tView.nFirst = 0;
    pThis->pContext->pDevice->CreateView(&pResource, &tView, pHandle);
}
