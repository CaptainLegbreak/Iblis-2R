struct D3D12CommandSignature;
struct D3D12Resource;

struct D3D12GraphicsCommandList
{
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void ExecuteIndirect(
        D3D12CommandSignature* pCommandSignature,
        unsigned int MaxCommandCount,
        D3D12Resource* pArgumentBuffer,
        unsigned long long ArgumentBufferOffset,
        D3D12Resource* pCountBuffer,
        unsigned long long CountBufferOffset);
};

struct D3D12DeviceContext
{
    unsigned char pad00[0xAE0];
    D3D12CommandSignature* pCommandSignature;
};

struct D3D12BufferWrapper
{
    void* pPad00;
    D3D12Resource* pResource;
};

struct Owner_140A38AC0
{
    unsigned char pad00[0x28];
    D3D12DeviceContext* pDevice;
    D3D12GraphicsCommandList* pCommandList;
};

void sub_0000000140A38AC0(Owner_140A38AC0* pThis);   // 0x0000000140A38AC0

// 0x0000000140A2C540
unsigned int sub_0000000140A2C540(
    Owner_140A38AC0* pThis,
    D3D12BufferWrapper* pArgBuffer,
    unsigned int nArgOffset,
    unsigned int nMaxCount,
    D3D12BufferWrapper* pCountBuffer,
    unsigned int nCountOffset)
{
    sub_0000000140A38AC0(pThis);
    D3D12CommandSignature* pSig = pThis->pDevice->pCommandSignature;
    if (pCountBuffer)
    {
        pThis->pCommandList->ExecuteIndirect(
            pSig,
            nMaxCount,
            pArgBuffer->pResource,
            nArgOffset,
            pCountBuffer->pResource,
            nCountOffset);
    }
    else
    {
        pThis->pCommandList->ExecuteIndirect(
            pSig,
            nMaxCount,
            pArgBuffer->pResource,
            nArgOffset,
            nullptr,
            nCountOffset);
    }
    return 0xFFFFFFFFu;
}
