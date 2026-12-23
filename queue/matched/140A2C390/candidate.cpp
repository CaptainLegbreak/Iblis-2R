struct Renderer_140A2C390
{
    void** pVtbl;
};

typedef void (*DrawFn_140A2C390)(Renderer_140A2C390* pRenderer, void* pResource, int nMode, void* pSource, unsigned long long nIndex,
                         void* pReserved0, void* pReserved1);

struct Owner_140A2C390
{
    char pad0[0xAE8];
    void* pResource;   // 0xAE8
};

struct Source_140A2C390
{
    void* p00;
    void* pData;   // 0x08
};

struct Owner_140A38B30
{
    char pad0[0x28];
    Owner_140A2C390* pOwner;                // 0x28
    Renderer_140A2C390* pRenderer;   // 0x30
};

void sub_0000000140A38B30(Owner_140A38B30* pOwner);   // 0x0000000140A38B30

// 0x0000000140A2C390
int sub_0000000140A2C390(Owner_140A38B30* pView, Source_140A2C390* pSource, unsigned int nIndex)
{
    sub_0000000140A38B30(pView);
    Renderer_140A2C390* pRenderer = pView->pRenderer;
    ((DrawFn_140A2C390)pRenderer->pVtbl[0x1D8 / 8])(pRenderer, pView->pOwner->pResource, 1, pSource->pData, nIndex,
                                                    nullptr, nullptr);
    return -1;
}
