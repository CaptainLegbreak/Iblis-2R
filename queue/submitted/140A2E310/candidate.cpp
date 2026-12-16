struct Resource_140A2F2A0
{
    void* p00;
    void* pData;   // 0x08
};

struct TextureView_140A2E310
{
    unsigned char pad00[0x18];
    void* pResource;                // 0x18
    unsigned char pad20[0x04];
    unsigned int nFlags;            // 0x24
    unsigned char pad28[0x04];
    unsigned int nSubresource;      // 0x2C
    Resource_140A2F2A0* pTrack;    // 0x30
};

struct CommandList_140A2E310
{
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18();
    virtual void ResolveSubresource(
        void* pDstResource,
        unsigned int nDstSubresource,
        void* pSrcResource,
        unsigned int nSrcSubresource,
        unsigned int nFormat);   // +0x98
};

struct CommandContext_140A2E310
{
    unsigned char pad00[0x30];
    CommandList_140A2E310* pCommandList;   // 0x30
    unsigned char pad38[0x20];
    void* pTracker;                        // 0x58
};

extern const unsigned int g_00000001416708E0[];   // 0x00000001416708E0
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pTrack);   // 0x0000000140A1EA30

// 0x0000000140A2E310
void sub_0000000140A2E310(
    CommandContext_140A2E310* pThis,
    TextureView_140A2E310* pSrc,
    TextureView_140A2E310* pDst)
{
    pThis->pCommandList->ResolveSubresource(
        pDst->pResource,
        pDst->nSubresource,
        pSrc->pResource,
        pSrc->nSubresource,
        g_00000001416708E0[(unsigned char)(pDst->nFlags >> 4)]);
    if (pSrc->pTrack && pSrc->pTrack->pData)
    {
        sub_0000000140A1EA30(pThis->pTracker, pSrc->pTrack);
    }
    if (pDst->pTrack && pDst->pTrack->pData)
    {
        sub_0000000140A1EA30(pThis->pTracker, pDst->pTrack);
    }
}
