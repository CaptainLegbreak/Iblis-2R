struct Instance_1415BB0D0;
Instance_1415BB0D0* sub_000000014085BA30();   // 0x000000014085BA30
struct Camera_1405F9FB0;
Camera_1405F9FB0* sub_0000000140872F80();   // 0x0000000140872F80
struct Batch_140887A70;
struct Renderer_140887A70;
void sub_0000000140887A70(Batch_140887A70* pBatch, Renderer_140887A70* pRenderer);   // 0x0000000140887A70
struct Owner_140887BA0;
struct Context_140887BA0;
void sub_0000000140887BA0(Owner_140887BA0* pOwner, Context_140887BA0* pContext);   // 0x0000000140887BA0
void sub_0000000140980790(void* pList, void* pItem, char nFlags);   // 0x0000000140980790
extern char g_0000000141D0CF60[];   // 0x0000000141D0CF60

struct View_1408C0C70
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};
void sub_000000014095DBB0(void* pPass, void* pContext, Camera_1405F9FB0* pCamera, int nFlags, View_1408C0C70 tView);   // 0x000000014095DBB0

struct Entry_1408C0C70
{
    unsigned int nKey;                      // 0x00
    View_1408C0C70 tView;                   // 0x08
    void* p18;                              // 0x18
};

// A map kept as a sorted array.
struct FlatMap_1408C0C70
{
    Entry_1408C0C70* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_1408C0C70* LowerBound(const unsigned int& nKey) const
    {
        Entry_1408C0C70* pFirst = pData;
        Entry_1408C0C70* pLast = pData + nSize;
        while (pFirst != pLast)
        {
            Entry_1408C0C70* pMiddle = pFirst + (pLast - pFirst) / 2;
            if (pMiddle->nKey < nKey)
                pFirst = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pFirst;
    }
    Entry_1408C0C70* Find(const unsigned int& nKey) const
    {
        Entry_1408C0C70* pEnd = pData + nSize;
        Entry_1408C0C70* pEntry = LowerBound(nKey);
        if (pEntry != pEnd)
            pEntry = pEntry->nKey <= nKey ? pEntry : pEnd;
        return pEntry;
    }
};

struct Views_1408C0C70
{
    char pad0000[0x3838];
    FlatMap_1408C0C70 tByName;              // 0x3838
};
struct Context_1408C0C70
{
    void* p00;                              // 0x00
    char pad08[0x20 - 8];
    Views_1408C0C70* pViews;                // 0x20
};
struct Passes_1408C0C70
{
    char pad00000[0x12510];
    char tPass[8];                          // 0x12510
};
struct Owner_1408C0C70
{
    void* p00;
    Passes_1408C0C70* pPasses;              // 0x08
};

// Draws the pass that goes to the view with one fixed name.
// 0x00000001408C0C70
void sub_00000001408C0C70(Owner_1408C0C70* pOwner, Context_1408C0C70* pContext)
{
    Passes_1408C0C70* pPasses = pOwner->pPasses;
    sub_000000014085BA30();
    Camera_1405F9FB0* pCamera = sub_0000000140872F80();
    sub_0000000140887A70((Batch_140887A70*)sub_000000014085BA30(), (Renderer_140887A70*)pContext->p00);
    sub_0000000140887BA0((Owner_140887BA0*)sub_000000014085BA30(), (Context_140887BA0*)pContext->p00);
    const Entry_1408C0C70* pEntry = pContext->pViews->tByName.Find(0xF70BF6C0);
    void* pFirst = pEntry->tView.pFirst;
    void* pSecond = pEntry->tView.pSecond;
    sub_0000000140980790(g_0000000141D0CF60, pContext, 9);
    sub_000000014095DBB0(pPasses->tPass, pContext, pCamera, 0x2000, View_1408C0C70{ pFirst, pSecond });
}
