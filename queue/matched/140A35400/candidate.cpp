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

struct ID3D12GraphicsCommandList4_140A35400
{
    void** pVtbl;

    void DispatchRays(const D3D12_DISPATCH_RAYS_DESC* pDesc)
    {
        typedef void (*Fn)(ID3D12GraphicsCommandList4_140A35400*, const D3D12_DISPATCH_RAYS_DESC*);
        ((Fn)pVtbl[0x260 / 8])(this, pDesc);
    }
};

// A GPU buffer: its GPU address at 0x10.
struct Buffer_140A35400
{
    char pad0x00[0x10];
    unsigned long long nGpuAddress;         // 0x10
};

struct ShaderRecord_140A35400
{
    Buffer_140A35400* pBuffer;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
};

struct ShaderTable_140A35400
{
    Buffer_140A35400* pBuffer;              // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nSize;                     // 0x0C
    unsigned int nStride;                   // 0x10
};

struct DispatchRaysArgs_140A35400
{
    ShaderRecord_140A35400 tRayGen;         // 0x00
    ShaderTable_140A35400 tMiss;            // 0x10
    ShaderTable_140A35400 tHitGroup;        // 0x28
    Buffer_140A35400* pCallableBuffer;      // 0x40
    unsigned int nCallableOffset;           // 0x48
    unsigned int nCallableSize;             // 0x4C
    unsigned int nCallableStride;           // 0x50
    unsigned int nWidth;                    // 0x54
    unsigned int nHeight;                   // 0x58
    unsigned int nDepth;                    // 0x5C
};

struct CommandList_140A35400
{
    char pad0x00[0x80];
    ID3D12GraphicsCommandList4_140A35400* pList;   // 0x80
};

struct Owner_140A38B30;
void sub_0000000140A38B30(Owner_140A38B30* pOwner);   // 0x0000000140A38B30

// Flushes pending state, then dispatches rays with the shader tables given (the callable table is optional).
// 0x0000000140A35400
void sub_0000000140A35400(CommandList_140A35400* pThis, const DispatchRaysArgs_140A35400* pArgs)
{
    sub_0000000140A38B30(reinterpret_cast<Owner_140A38B30*>(pThis));
    Buffer_140A35400* pCallable = pArgs->pCallableBuffer;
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
