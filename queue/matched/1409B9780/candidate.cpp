struct Renderer_1409B9780
{
    void** pVtbl;
};

typedef void (*DrawFn_1409B9780)(Renderer_1409B9780* pRenderer, void* pResource, int nMode, void* pSource, unsigned long long nIndex,
                         void* pReserved0, void* pReserved1);

struct Owner_1409B9780
{
    char pad0[0xAE8];
    void* pResource;   // 0xAE8
};

struct Source_1409B9780
{
    void* p00;
    void* pData;   // 0x08
};

struct Owner_1409C5E40
{
    char pad0[0x28];
    Owner_1409B9780* pOwner;                // 0x28
    Renderer_1409B9780* pRenderer;   // 0x30
};

void sub_00000001409C5E40(Owner_1409C5E40* pOwner);   // 0x00000001409C5E40

// 0x00000001409B9780
int sub_00000001409B9780(Owner_1409C5E40* pView, Source_1409B9780* pSource, unsigned int nIndex)
{
    sub_00000001409C5E40(pView);
    Renderer_1409B9780* pRenderer = pView->pRenderer;
    ((DrawFn_1409B9780)pRenderer->pVtbl[0x1D8 / 8])(pRenderer, pView->pOwner->pResource, 1, pSource->pData, nIndex,
                                                    nullptr, nullptr);
    return -1;
}
