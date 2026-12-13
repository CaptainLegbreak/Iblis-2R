// Sets one scissor rectangle on the context's command list (x, y, width, height to left, top, right, bottom).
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

struct Region_140A32D90
{
    int nX;                             // 0x00
    int nY;                             // 0x04
    int nWidth;                         // 0x08
    int nHeight;                        // 0x0C
};

struct Context_140A32D90
{
    char pad0x00[0x10];
    ID3D12GraphicsCommandList* pCommandList;   // 0x10
};

// 0x0000000140A32D90
void sub_0000000140A32D90(Context_140A32D90* pContext, const Region_140A32D90* pRegion)
{
    D3D12_RECT tRect;
    tRect.left = pRegion->nX;
    tRect.top = pRegion->nY;
    tRect.right = pRegion->nX + pRegion->nWidth;
    tRect.bottom = pRegion->nY + pRegion->nHeight;
    pContext->pCommandList->RSSetScissorRects(1, &tRect);
}
