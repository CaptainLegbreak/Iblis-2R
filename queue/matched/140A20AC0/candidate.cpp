// 0x0000000140A20AC0  creates a D3D12 descriptor heap from the owner's type, size and flags, records the heap's CPU
// start handle (and its GPU start when the heap is shader-visible) and the device's increment for that heap type.

struct GUID_140A20AC0
{
    unsigned int Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};

// IID_ID3D12DescriptorHeap
extern const GUID_140A20AC0 g_0000000141765F08;   // 0x0000000141765F08

struct D3D12_DESCRIPTOR_HEAP_DESC_140A20AC0
{
    int Type;                           // 0x00
    unsigned int NumDescriptors;        // 0x04
    int Flags;                          // 0x08
    unsigned int NodeMask;              // 0x0C
};

struct D3D12_CPU_DESCRIPTOR_HANDLE_140A20AC0
{
    unsigned long long ptr;
};

struct D3D12_GPU_DESCRIPTOR_HANDLE_140A20AC0
{
    unsigned long long ptr;
};

// The ID3D12DescriptorHeap methods these calls reach, in the interface's vtable order (d3d12.h).
struct ID3D12DescriptorHeap_140A20AC0
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetPrivateData(const void* guid, unsigned int* pDataSize, void* pData);
    virtual long __stdcall SetPrivateData(const void* guid, unsigned int DataSize, const void* pData);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* pData);
    virtual long __stdcall SetName(const wchar_t* Name);
    virtual long __stdcall GetDevice(const void* riid, void** ppvDevice);
    virtual D3D12_DESCRIPTOR_HEAP_DESC_140A20AC0 __stdcall GetDesc();
    virtual D3D12_CPU_DESCRIPTOR_HANDLE_140A20AC0 __stdcall GetCPUDescriptorHandleForHeapStart();
    virtual D3D12_GPU_DESCRIPTOR_HANDLE_140A20AC0 __stdcall GetGPUDescriptorHandleForHeapStart();
};

// The ID3D12Device methods these calls reach, in the interface's vtable order (d3d12.h).
struct ID3D12Device_140A20AC0
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetPrivateData(const void* guid, unsigned int* pDataSize, void* pData);
    virtual long __stdcall SetPrivateData(const void* guid, unsigned int DataSize, const void* pData);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* pData);
    virtual long __stdcall SetName(const wchar_t* Name);
    virtual unsigned int __stdcall GetNodeCount();
    virtual long __stdcall CreateCommandQueue(const void* pDesc, const void* riid, void** ppCommandQueue);
    virtual long __stdcall CreateCommandAllocator(int type, const void* riid, void** ppCommandAllocator);
    virtual long __stdcall CreateGraphicsPipelineState(const void* pDesc, const void* riid, void** ppPipelineState);
    virtual long __stdcall CreateComputePipelineState(const void* pDesc, const void* riid, void** ppPipelineState);
    virtual long __stdcall CreateCommandList(unsigned int nodeMask, int type, void* pCommandAllocator, void* pInitialState, const void* riid, void** ppCommandList);
    virtual long __stdcall CheckFeatureSupport(int Feature, void* pFeatureSupportData, unsigned int FeatureSupportDataSize);
    virtual long __stdcall CreateDescriptorHeap(const D3D12_DESCRIPTOR_HEAP_DESC_140A20AC0* pDescriptorHeapDesc, const void* riid, void** ppvHeap);
    virtual unsigned int __stdcall GetDescriptorHandleIncrementSize(int DescriptorHeapType);
};

struct Device_140A20AC0
{
    char pad0x00[0x68];
    ID3D12Device_140A20AC0* pDevice;    // 0x68
};

struct DescriptorHeap_140A20AC0
{
    char pad0x00[0xB8];
    D3D12_CPU_DESCRIPTOR_HANDLE_140A20AC0 tCpuStart;   // 0xB8
    D3D12_GPU_DESCRIPTOR_HANDLE_140A20AC0 tGpuStart;   // 0xC0
    char pad0xC8[0x10];
    unsigned int nCount;                // 0xD8
    char pad0xDC[0x0C];
    ID3D12DescriptorHeap_140A20AC0* pHeap;   // 0xE8
    int nType;                          // 0xF0
    int nFlags;                         // 0xF4
    unsigned int nIncrement;            // 0xF8
};

// 0x0000000140A20AC0
long sub_0000000140A20AC0(DescriptorHeap_140A20AC0* pThis, Device_140A20AC0* pDevice)
{
    D3D12_DESCRIPTOR_HEAP_DESC_140A20AC0 tDesc;
    tDesc.Type = pThis->nType;
    tDesc.NumDescriptors = pThis->nCount;
    tDesc.NodeMask = 0;
    tDesc.Flags = pThis->nFlags;
    long hResult = pDevice->pDevice->CreateDescriptorHeap(&tDesc, &g_0000000141765F08, (void**)&pThis->pHeap);
    if (hResult < 0)
        return hResult;
    pThis->tCpuStart = pThis->pHeap->GetCPUDescriptorHandleForHeapStart();
    if (pThis->nFlags & 1)
        pThis->tGpuStart = pThis->pHeap->GetGPUDescriptorHandleForHeapStart();
    pThis->nIncrement = pDevice->pDevice->GetDescriptorHandleIncrementSize(tDesc.Type);
    return hResult;
}
