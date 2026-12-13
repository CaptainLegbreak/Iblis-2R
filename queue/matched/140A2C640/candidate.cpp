struct Renderer_140A2C640
{
    void** pVtbl;
};

typedef void (*DrawFn_140A2C640)(Renderer_140A2C640* pRenderer, void* pResource, int nMode, void* pSource, unsigned long long nIndex,
                         void* pReserved0, void* pReserved1);

struct Owner_140A2C640
{
    char pad0[0xAF0];
    void* pResource;   // 0xAF0
};

struct Source_140A2C640
{
    void* p00;
    void* pData;   // 0x08
};

struct View_140A2C640
{
    char pad0[0x28];
    Owner_140A2C640* pOwner;                // 0x28
    Renderer_140A2C640* pRenderer;   // 0x30
};

void sub_0000000140A38AC0(View_140A2C640* pView);   // 0x0000000140A38AC0
// iblis: differs the same view, typed here with the owner at 0x28 that this caller reads

// 0x0000000140A2C640
int sub_0000000140A2C640(View_140A2C640* pView, Source_140A2C640* pSource, unsigned int nIndex)
{
    sub_0000000140A38AC0(pView);
    Renderer_140A2C640* pRenderer = pView->pRenderer;
    ((DrawFn_140A2C640)pRenderer->pVtbl[0x1D8 / 8])(pRenderer, pView->pOwner->pResource, 1, pSource->pData, nIndex,
                                                    nullptr, nullptr);
    return -1;
}
