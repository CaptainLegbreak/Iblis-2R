// 0x0000000140D13890

namespace {

struct D2UIPointStrc
{
    int nX;
    int nY;
    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;
    D2UIPointStrc tSize;
    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;            // +0x30
    char _unk0x38[0x18];
    bool bFlag50;                       // +0x50
    bool bFlag51;                       // +0x51
    bool bFitToParent;                  // +0x52
    char _unk0x53[5];
    D2UIWidgetStrc** ppChildren;        // +0x58
    unsigned long long nChildren;       // +0x60
    char _unk0x68[8];
    D2UIRectStrc tRect;                 // +0x70
    char _unk0x80[0x1A8];
    D2UIPointStrc tLastSize;            // +0x228
    __declspec(noinline) D2UIRectStrc GetRect() const;   // 0x0000000140667940
};

__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc parent = pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return tRect;
}

__forceinline D2UIRectStrc InlineRect_140D13890(const D2UIWidgetStrc* p, bool bFitToParent)
{
    if (bFitToParent)
    {
        const D2UIRectStrc parent = p->pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return p->tRect;
}

struct Vtbl
{
    void* f0;
    void* f8;
    void (*f10)(D2UIWidgetStrc*);
};

} // namespace

struct Target_0000000140CB3B10;
void sub_0000000140D139A0(Target_0000000140CB3B10* pTarget);   // 0x0000000140D139A0
void sub_0000000140676EB0(D2UIWidgetStrc* pWidget);   // 0x0000000140676EB0
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0

// 0x0000000140D13890
void sub_0000000140D13890(D2UIWidgetStrc* pWidget)
{
    sub_0000000140D139A0(reinterpret_cast<Target_0000000140CB3B10*>(pWidget));
    sub_0000000140676EB0(pWidget);
    const bool bFits = pWidget->bFitToParent;
    D2UIPointStrc tSize = InlineRect_140D13890(pWidget, bFits).tSize;
    if (pWidget->tLastSize.nX != tSize.nX || pWidget->tLastSize.nY != tSize.nY)
    {
        D2UIPointStrc tNew = InlineRect_140D13890(pWidget, bFits).tSize;
        pWidget->tLastSize = D2UIPointStrc(tNew.nX, tNew.nY);
        sub_00000001406770C0(reinterpret_cast<Target_0000000140CB3B10*>(pWidget));
    }
    if (pWidget->bFlag50)
    {
        D2UIWidgetStrc** ppChild = pWidget->ppChildren;
        D2UIWidgetStrc** ppEnd = ppChild + pWidget->nChildren;
        while (ppChild != ppEnd)
        {
            D2UIWidgetStrc* pChild = *ppChild;
            if (pChild->bFlag50)
                (*reinterpret_cast<Vtbl**>(pChild))->f10(pChild);
            ++ppChild;
        }
    }
}
