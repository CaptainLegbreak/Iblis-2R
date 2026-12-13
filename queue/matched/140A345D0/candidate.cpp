// Binds a pipeline: its state object and topology on the command list, then records its root data and marks
// the bindings dirty.
// The ID3D12GraphicsCommandList methods these calls reach, in the interface's vtable order (d3d12.h).
struct D3D12_RECT
{
    int left;
    int top;
    int right;
    int bottom;
};

struct ID3D12PipelineState;

struct ID3D12GraphicsCommandList
{
    virtual long __stdcall QueryInterface(const void* riid, void** ppvObject);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual long __stdcall GetPrivateData(const void* guid, unsigned int* pDataSize, void* pData);
    virtual long __stdcall SetPrivateData(const void* guid, unsigned int DataSize, const void* pData);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* pData);
    virtual long __stdcall SetName(const wchar_t* Name);
    virtual long __stdcall GetDevice(const void* riid, void** ppvDevice);
    virtual int __stdcall GetType();
    virtual long __stdcall Close();
    virtual long __stdcall Reset(void* pAllocator, ID3D12PipelineState* pInitialState);
    virtual void __stdcall ClearState(ID3D12PipelineState* pPipelineState);
    virtual void __stdcall DrawInstanced(unsigned int VertexCountPerInstance, unsigned int InstanceCount, unsigned int StartVertexLocation, unsigned int StartInstanceLocation);
    virtual void __stdcall DrawIndexedInstanced(unsigned int IndexCountPerInstance, unsigned int InstanceCount, unsigned int StartIndexLocation, int BaseVertexLocation, unsigned int StartInstanceLocation);
    virtual void __stdcall Dispatch(unsigned int X, unsigned int Y, unsigned int Z);
    virtual void __stdcall CopyBufferRegion(void* pDstBuffer, unsigned long long DstOffset, void* pSrcBuffer, unsigned long long SrcOffset, unsigned long long NumBytes);
    virtual void __stdcall CopyTextureRegion(const void* pDst, unsigned int DstX, unsigned int DstY, unsigned int DstZ, const void* pSrc, const void* pSrcBox);
    virtual void __stdcall CopyResource(void* pDstResource, void* pSrcResource);
    virtual void __stdcall CopyTiles(void* pTiledResource, const void* pStart, const void* pSize, void* pBuffer, unsigned long long BufferStartOffsetInBytes, int Flags);
    virtual void __stdcall ResolveSubresource(void* pDstResource, unsigned int DstSubresource, void* pSrcResource, unsigned int SrcSubresource, int Format);
    virtual void __stdcall IASetPrimitiveTopology(int PrimitiveTopology);
    virtual void __stdcall RSSetViewports(unsigned int NumViewports, const void* pViewports);
    virtual void __stdcall RSSetScissorRects(unsigned int NumRects, const D3D12_RECT* pRects);
    virtual void __stdcall OMSetBlendFactor(const float BlendFactor[4]);
    virtual void __stdcall OMSetStencilRef(unsigned int StencilRef);
    virtual void __stdcall SetPipelineState(ID3D12PipelineState* pPipelineState);
};

struct Pipeline_140A345D0
{
    char pad0x00[0x08];
    ID3D12PipelineState* pState;        // 0x08
    int nTopology;                      // 0x10
    char pad0x14[0x04];
    void* pRootData;                    // 0x18
    unsigned int nRootDataSize;         // 0x20
};

struct Context_140A345D0
{
    char pad0x00[0x30];
    ID3D12GraphicsCommandList* pCommandList;   // 0x30
    char padA[0xF8 - 0x30 - 8];
    unsigned long long nAllBindings;    // 0xF8
    unsigned long long nDirtyBindings;  // 0x100
    char padB[0x160 - 0x100 - 8];
    void* pRootData;                    // 0x160
    unsigned int nRootDataSize;         // 0x168
};

// 0x0000000140A345D0
void sub_0000000140A345D0(Context_140A345D0* pContext, const Pipeline_140A345D0* pPipeline)
{
    pContext->pCommandList->SetPipelineState(pPipeline->pState);
    pContext->pCommandList->IASetPrimitiveTopology(pPipeline->nTopology);
    void* pRootData = pPipeline->pRootData;
    unsigned int nRootDataSize = pPipeline->nRootDataSize;
    pContext->pRootData = pRootData;
    pContext->nDirtyBindings |= pContext->nAllBindings;
    pContext->nRootDataSize = nRootDataSize;
}
