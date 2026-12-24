struct D3D12_GPU_VIRTUAL_ADDRESS_RANGE
{
    unsigned long long StartAddress;
    unsigned long long SizeInBytes;
};

struct D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE
{
    unsigned long long StartAddress;
    unsigned long long SizeInBytes;
    unsigned long long StrideInBytes;
};

struct D3D12_DISPATCH_RAYS_DESC
{
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE RayGenerationShaderRecord;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE MissShaderTable;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE HitGroupTable;
    D3D12_GPU_VIRTUAL_ADDRESS_RANGE_AND_STRIDE CallableShaderTable;
    unsigned int Width;
    unsigned int Height;
    unsigned int Depth;
};

struct ID3D12GraphicsCommandList4_1409C2710
{
    void** pVtbl;

    void DispatchRays(const D3D12_DISPATCH_RAYS_DESC* pDesc)
    {
        typedef void (*Fn)(ID3D12GraphicsCommandList4_1409C2710*, const D3D12_DISPATCH_RAYS_DESC*);
        ((Fn)pVtbl[0x260 / 8])(this, pDesc);
    }
};

// A GPU buffer: its GPU address at 0x10.
struct Buffer_1409C2710
{
    char pad0x00[0x10];
    unsigned long long nGpuAddress;         // 0x10
};

struct ShaderRecord_1409C2710
{
    Buffer_1409C2710* pBuffer;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
};

struct ShaderTable_1409C2710
{
    Buffer_1409C2710* pBuffer;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10
};

struct DispatchRaysArgs_1409C2710
{
    ShaderRecord_1409C2710 tRayGen;         // 0x00
    ShaderTable_1409C2710 tMiss;            // 0x10
    ShaderTable_1409C2710 tHitGroup;        // 0x28
    Buffer_1409C2710* pCallableBuffer;      // 0x40
    unsigned int nCallableOffset;           // 0x48
    unsigned int nCallableSize;             // 0x4C
    unsigned int nCallableStride;           // 0x50
    unsigned int nWidth;                    // 0x54
    unsigned int nHeight;                   // 0x58
    unsigned int nDepth;                    // 0x5C
};

struct CommandList_1409C2710
{
    char pad0x00[0x80];
    ID3D12GraphicsCommandList4_1409C2710* pList;   // 0x80
};

struct Owner_1409C5E40;
void sub_00000001409C5E40(Owner_1409C5E40* pOwner);   // 0x00000001409C5E40

// Flushes pending state, then dispatches rays with the shader tables given (the callable table is optional).
// 0x00000001409C2710
void sub_00000001409C2710(CommandList_1409C2710* pThis, const DispatchRaysArgs_1409C2710* pArgs)
{
    sub_00000001409C5E40(reinterpret_cast<Owner_1409C5E40*>(pThis));
    Buffer_1409C2710* pCallable = pArgs->pCallableBuffer;
    D3D12_DISPATCH_RAYS_DESC tDesc = {};
    tDesc.RayGenerationShaderRecord.StartAddress = pArgs->tRayGen.pBuffer->nGpuAddress + pArgs->tRayGen.nOffset;
    tDesc.RayGenerationShaderRecord.SizeInBytes = pArgs->tRayGen.nSize;
    tDesc.MissShaderTable.StartAddress = pArgs->tMiss.pBuffer->nGpuAddress + pArgs->tMiss.nOffset;
    tDesc.MissShaderTable.SizeInBytes = pArgs->tMiss.nSize;
    tDesc.MissShaderTable.StrideInBytes = pArgs->tMiss.nStride;
    tDesc.HitGroupTable.StartAddress = pArgs->tHitGroup.pBuffer->nGpuAddress + pArgs->tHitGroup.nOffset;
    tDesc.HitGroupTable.SizeInBytes = pArgs->tHitGroup.nSize;
    tDesc.HitGroupTable.StrideInBytes = pArgs->tHitGroup.nStride;
    if (pCallable)
    {
        tDesc.CallableShaderTable.StartAddress = pCallable->nGpuAddress + pArgs->nCallableOffset;
        tDesc.CallableShaderTable.SizeInBytes = pArgs->nCallableSize;
        tDesc.CallableShaderTable.StrideInBytes = pArgs->nCallableStride;
    }
    tDesc.Width = pArgs->nWidth;
    tDesc.Height = pArgs->nHeight;
    tDesc.Depth = pArgs->nDepth;
    pThis->pList->DispatchRays(&tDesc);
}
