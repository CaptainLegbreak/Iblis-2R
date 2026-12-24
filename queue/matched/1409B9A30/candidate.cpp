struct Renderer_1409B9A30
{
    void** pVtbl;
};

typedef void (*DrawFn_1409B9A30)(Renderer_1409B9A30* pRenderer, void* pResource, int nMode, void* pSource, unsigned long long nIndex,
                         void* pReserved0, void* pReserved1);

struct Owner_1409B9A30
{
    char pad0[0xAF0];
    void* pResource;   // 0xAF0
};

struct Source_1409B9A30
{
    void* p00;
    void* pData;   // 0x08
};

struct View_1409B9A30
{
    char pad0[0x28];
    Owner_1409B9A30* pOwner;                // 0x28
    Renderer_1409B9A30* pRenderer;   // 0x30
};

void sub_00000001409C5DD0(View_1409B9A30* pView);   // 0x00000001409C5DD0
// iblis: differs the same view, typed here with the owner at 0x28 that this caller reads

// 0x00000001409B9A30
int sub_00000001409B9A30(View_1409B9A30* pView, Source_1409B9A30* pSource, unsigned int nIndex)
{
    sub_00000001409C5DD0(pView);
    Renderer_1409B9A30* pRenderer = pView->pRenderer;
    ((DrawFn_1409B9A30)pRenderer->pVtbl[0x1D8 / 8])(pRenderer, pView->pOwner->pResource, 1, pSource->pData, nIndex,
                                                    nullptr, nullptr);
    return -1;
}
