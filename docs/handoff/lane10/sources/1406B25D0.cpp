// A widget's rectangle in the coordinates of the view's root: its own size, at the sum of the positions of the
// widget and each parent up to the root, handed to the view's virtual at +0x88. Nothing happens for a widget
// outside the root's tree.

namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70

    D2UIRectStrc GetRect() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc tParentRect = pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}

inline D2UIRectStrc GetRectInlined_1406B25D0(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

class View_1406B25D0
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void ShowRect(D2UIRectStrc tRect);   // +0x88

    char _unk0x08[0x88];
    D2UIWidgetStrc* pRoot;                             // +0x90

    void ShowWidget(D2UIWidgetStrc* pWidget);
};

// 0x00000001406B25D0
void View_1406B25D0::ShowWidget(D2UIWidgetStrc* pWidget)
{
    if (!pWidget)
        return;

    D2UIRectStrc tRect = GetRectInlined_1406B25D0(pWidget);
    int nX = 0;
    int nY = 0;
    for (D2UIWidgetStrc* pCurrent = pWidget; pCurrent; pCurrent = pCurrent->pParent)
    {
        if (pCurrent == pRoot)
        {
            tRect.tPosition = D2UIPointStrc(nX, nY);
            ShowRect(tRect);
            return;
        }

        nX += GetRectInlined_1406B25D0(pCurrent).tPosition.nX;
        nY += GetRectInlined_1406B25D0(pCurrent).tPosition.nY;
    }
}
