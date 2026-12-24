struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880
struct Camera_14058B180;
Camera_14058B180* sub_0000000140801D40();   // 0x0000000140801D40
struct Batch_1408166D0;
struct Renderer_1408166D0;
void sub_00000001408166D0(Batch_1408166D0* pBatch, Renderer_1408166D0* pRenderer);   // 0x00000001408166D0
struct Owner_140816800;
struct Context_140816800;
void sub_0000000140816800(Owner_140816800* pOwner, Context_140816800* pContext);   // 0x0000000140816800
void sub_000000014090DBF0(void* pList, void* pItem, char nFlags);   // 0x000000014090DBF0
extern char g_0000000141C1DD90[];   // 0x0000000141C1DD90

struct View_14084F770
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};
void sub_00000001408EAEE0(void* pPass, void* pContext, Camera_14058B180* pCamera, int nFlags, View_14084F770 tView);   // 0x00000001408EAEE0

struct Entry_14084F770
{
    unsigned int nKey;                      // 0x00
    View_14084F770 tView;                   // 0x08
    void* p18;                              // 0x18
};

// A map kept as a sorted array.
struct FlatMap_14084F770
{
    Entry_14084F770* pData;                 // 0x00
    unsigned long long nSize;               // 0x08

    Entry_14084F770* LowerBound(const unsigned int& nKey) const
    {
        Entry_14084F770* pFirst = pData;
        Entry_14084F770* pLast = pData + nSize;
        while (pFirst != pLast)
        {
            Entry_14084F770* pMiddle = pFirst + (pLast - pFirst) / 2;
            if (pMiddle->nKey < nKey)
                pFirst = pMiddle + 1;
            else
                pLast = pMiddle;
        }
        return pFirst;
    }
    Entry_14084F770* Find(const unsigned int& nKey) const
    {
        Entry_14084F770* pEnd = pData + nSize;
        Entry_14084F770* pEntry = LowerBound(nKey);
        if (pEntry != pEnd)
            pEntry = pEntry->nKey <= nKey ? pEntry : pEnd;
        return pEntry;
    }
};

struct Views_14084F770
{
    char pad0000[0x3838];
    FlatMap_14084F770 tByName;              // 0x3838
};
struct Context_14084F770
{
    void* p00;                              // 0x00
    char pad08[0x20 - 8];
    Views_14084F770* pViews;                // 0x20
};
struct Passes_14084F770
{
    char pad00000[0x12510];
    char tPass[8];                          // 0x12510
};
struct Owner_14084F770
{
    void* p00;
    Passes_14084F770* pPasses;              // 0x08
};

// Draws the pass that goes to the view with one fixed name.
// 0x000000014084F770
void sub_000000014084F770(Owner_14084F770* pOwner, Context_14084F770* pContext)
{
    Passes_14084F770* pPasses = pOwner->pPasses;
    sub_00000001407EA880();
    Camera_14058B180* pCamera = sub_0000000140801D40();
    sub_00000001408166D0((Batch_1408166D0*)sub_00000001407EA880(), (Renderer_1408166D0*)pContext->p00);
    sub_0000000140816800((Owner_140816800*)sub_00000001407EA880(), (Context_140816800*)pContext->p00);
    const Entry_14084F770* pEntry = pContext->pViews->tByName.Find(0xF70BF6C0);
    void* pFirst = pEntry->tView.pFirst;
    void* pSecond = pEntry->tView.pSecond;
    sub_000000014090DBF0(g_0000000141C1DD90, pContext, 9);
    sub_00000001408EAEE0(pPasses->tPass, pContext, pCamera, 0x2000, View_14084F770{ pFirst, pSecond });
}
