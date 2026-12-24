struct Resource_1409BC690
{
    void* p00;
    void* pData;   // 0x08
};

struct TextureView_1409BB700
{
    unsigned char pad00[0x18];
    void* pResource;                // 0x18
    unsigned char pad20[0x04];
    unsigned int nFlags;            // 0x24
    unsigned char pad28[0x04];
    unsigned int nSubresource;      // 0x2C
    Resource_1409BC690* pTrack;    // 0x30
};

struct CommandList_1409BB700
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

struct CommandContext_1409BB700
{
    unsigned char pad00[0x30];
    CommandList_1409BB700* pCommandList;   // 0x30
    unsigned char pad38[0x20];
    void* pTracker;                        // 0x58
};

extern const unsigned int g_000000014158EB30[];   // 0x000000014158EB30
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pTrack);   // 0x00000001409ABE20

// 0x00000001409BB700
void sub_00000001409BB700(
    CommandContext_1409BB700* pThis,
    TextureView_1409BB700* pSrc,
    TextureView_1409BB700* pDst)
{
    pThis->pCommandList->ResolveSubresource(
        pDst->pResource,
        pDst->nSubresource,
        pSrc->pResource,
        pSrc->nSubresource,
        g_000000014158EB30[(unsigned char)(pDst->nFlags >> 4)]);
    if (pSrc->pTrack && pSrc->pTrack->pData)
    {
        sub_00000001409ABE20(pThis->pTracker, pSrc->pTrack);
    }
    if (pDst->pTrack && pDst->pTrack->pData)
    {
        sub_00000001409ABE20(pThis->pTracker, pDst->pTrack);
    }
}
