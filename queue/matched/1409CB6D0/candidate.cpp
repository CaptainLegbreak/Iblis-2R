struct HeapInfo_1409CB6D0
{
    unsigned long long nSize;               // 0x00
    unsigned int nNodeMask;                 // 0x08
};

struct alignas(16) Range_1409CB6D0
{
    void* p0;
    void* p8;
};

struct GpuAllocator_1409CB6D0;
struct GpuAllocatorVtbl_1409CB6D0
{
    void* pSlot00;
    void* (*Allocate)(GpuAllocator_1409CB6D0* pThis, const HeapInfo_1409CB6D0* pInfo, void* pPool);   // 0x08
    void* pSlot10;
    void* (*GetHeap)(GpuAllocator_1409CB6D0* pThis, Range_1409CB6D0* pOut, void* pAllocation);       // 0x18
};
struct GpuAllocator_1409CB6D0
{
    GpuAllocatorVtbl_1409CB6D0* pVtbl;
};
extern void* g_0000000141DEAF30;   // 0x0000000141DEAF30
#define g_pAllocator_1409CB6D0 ((GpuAllocator_1409CB6D0*)g_0000000141DEAF30)

struct BufferDesc_1409CB6D0
{
    unsigned char nType;                    // 0x00
    unsigned int nFormat;                   // 0x04
    unsigned int nFlags;                    // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10

    BufferDesc_1409CB6D0() {}
};

struct ViewDesc_1409CB6D0
{
    void* pResource;                        // 0x00
    unsigned char bEnabled;                 // 0x08
    unsigned int nFirst;                    // 0x0C
    unsigned int nCount;                    // 0x10
    unsigned char nMask;                    // 0x14
};

struct Adapter_1409CB6D0
{
    char pad000[0x154];
    unsigned int nNodeMask;                 // 0x154
};

struct Device_1409CB6D0;
struct DeviceVtbl_1409CB6D0
{
    void* pSlot00;
    void (*CreatePlaced)(Device_1409CB6D0* pThis, void** ppResource, void* pHeap, const BufferDesc_1409CB6D0* pDesc, bool bFlag, void* pName);   // 0x08
};
class Device_1409CB6D0
{
public:
    virtual void Slot00();
    virtual void CreatePlacedV(void** ppResource, void* pHeap, const BufferDesc_1409CB6D0* pDesc, bool bFlag, void* pName);   // 0x08
    virtual void CreateCommitted(void** ppResource, const BufferDesc_1409CB6D0* pDesc, void* pData, void* pName);           // 0x10
    virtual void CreateView(void** ppResource, const ViewDesc_1409CB6D0* pDesc, void* pHandle);                            // 0x18
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48(); virtual void Slot50(); virtual void Slot58();
    virtual void Slot60(); virtual void Slot68(); virtual void Slot70();
    virtual Adapter_1409CB6D0* GetAdapter();                                                                                // 0x78
};

struct Element_1400959F0;
struct Array_1400959F0;
void sub_00000001400959F0(Array_1400959F0* pThis, unsigned long long nRequired);   // 0x00000001400959F0

// The views made, one for each row of the buffer.
struct ViewList_1409CB6D0
{
    void** ppViews;                         // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    // push_back of a reference that may point into the array itself.
    void PushBack(void* const& pView)
    {
        unsigned long long nIndex = (reinterpret_cast<long long>(&pView) - reinterpret_cast<long long>(ppViews)) >> 3;
        if (nCount == nCapacity)
            sub_00000001400959F0(reinterpret_cast<Array_1400959F0*>(this), nCapacity + 1);
        void** ppDest = ppViews + nCount;
        if (nIndex < nCount)
            *ppDest = ppViews[nIndex];
        else
            *ppDest = pView;
        ++nCount;
    }
};

struct Context_1409CB6D0
{
    char pad00[0x10];
    Device_1409CB6D0* pDevice;              // 0x10
};

struct Renderer_1409CB6D0
{
    Context_1409CB6D0* pContext;            // 0x00
    char pad08[0x10 - 0x08];
    unsigned int nWidth;                    // 0x10
    unsigned int nRows;                     // 0x14

    void sub_00000001409CB6D0(void** ppName, void* pUnused, ViewList_1409CB6D0* pViews, void** ppAllocation, void* pPool);
};

// Makes the buffer for the rows (placed in a heap from the GPU allocator when there is one, committed otherwise), then
// a view of each row, kept in the list.
// 0x00000001409CB6D0
void Renderer_1409CB6D0::sub_00000001409CB6D0(void** ppName, void* pUnused, ViewList_1409CB6D0* pViews, void** ppAllocation, void* pPool)
{
    BufferDesc_1409CB6D0 tDesc;
    tDesc.nFormat = 0xA20;
    tDesc.nFlags = 0;
    tDesc.nType = 2;
    tDesc.nStride = 0x30;
    tDesc.nSize = nWidth * nRows * 3 << 13;
    {
        void* pResource;
        if (g_0000000141DEAF30)
        {
            HeapInfo_1409CB6D0 tInfo;
            Range_1409CB6D0 tHeap;
            GpuAllocatorVtbl_1409CB6D0* pAllocatorVtbl = g_pAllocator_1409CB6D0->pVtbl;
            auto pfnAllocate = pAllocatorVtbl->Allocate;
            tInfo.nSize = tDesc.nSize;
            tInfo.nNodeMask = pContext->pDevice->GetAdapter()->nNodeMask;
            void* pAllocation = pfnAllocate(g_pAllocator_1409CB6D0, &tInfo, pPool);
            *ppAllocation = pAllocation;
            Device_1409CB6D0* pDevice = pContext->pDevice;
            auto pfnCreatePlaced = (*(DeviceVtbl_1409CB6D0**)pDevice)->CreatePlaced;
            auto pfnGetHeap = g_pAllocator_1409CB6D0->pVtbl->GetHeap;
            void* pHeap = pfnGetHeap(g_pAllocator_1409CB6D0, &tHeap, pAllocation);
            pfnCreatePlaced(pDevice, &pResource, pHeap, &tDesc, false, ppName);
        }
        else
        {
            pContext->pDevice->CreateCommitted(&pResource, &tDesc, nullptr, ppName);
        }
    }
    const unsigned int nRowSize = nWidth << 9;
    for (unsigned int i = 0; i < nRows; ++i)
    {
        ViewDesc_1409CB6D0 tView;
        void* pView;
        void* pHandle;
        tView.pResource = *ppName;
        tView.nMask = 0x88;
        tView.bEnabled = 1;
        tView.nCount = nRowSize;
        tView.nFirst = i * nRowSize;
        pContext->pDevice->CreateView(&pView, &tView, &pHandle);
        pViews->PushBack(pHandle);
    }
}
