struct Renderer_140A2C400
{
    void** pVtbl;
};

typedef void (*SetRectFn_140A2C400)(Renderer_140A2C400* pRenderer, int nLeft, int nTop, int nRight, int nBottom);

struct Rect_140A2C400
{
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
};

struct View_140A2C400
{
    char pad0[0x30];
    Renderer_140A2C400* pRenderer;   // 0x30
};

void sub_0000000140A38AC0(View_140A2C400* pView);   // 0x0000000140A38AC0

// 0x0000000140A2C400
int sub_0000000140A2C400(View_140A2C400* pView, Rect_140A2C400* pRect)
{
    sub_0000000140A38AC0(pView);
    Renderer_140A2C400* pRenderer = pView->pRenderer;
    ((SetRectFn_140A2C400)pRenderer->pVtbl[0x60 / 8])(pRenderer, pRect->nLeft, pRect->nTop, pRect->nRight, pRect->nBottom);
    return -1;
}
