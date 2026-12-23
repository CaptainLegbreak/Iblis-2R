// Shows or hides a panel's two sides from the two flags the check reports: with both set, both sides are turned off;
// otherwise both are turned on and the panel is placed so its centre sits at the offset (positive, negative or 0)
// the flags pick. Then every visible child is refreshed.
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

inline D2UIRectStrc GetRectInlined_140CCB050(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return pWidget->tRect;
}

void sub_0000000140CCADF0(bool* pFirst, bool* pSecond);   // 0x0000000140CCADF0

struct Panel_140CCB050 : D2UIWidgetStrc
{
};

class Side_140CCB050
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
    virtual void SetSecond(bool bOn);   // +0x48
    virtual void SetFirst(bool bOn);    // +0x50
};

class Child_140CCB050
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Refresh();             // +0x10

    char pad0x08[0x48];
    bool bVisible;                      // +0x50
};

struct Screen_140CCB050
{
    char pad0x000[0x50];
    bool bVisible;                      // +0x050
    char pad0x051[7];
    Child_140CCB050** ppChildren;       // +0x058
    unsigned long long nChildren;       // +0x060
    char pad0x068[0x178];
    int nOffset;                        // +0x1E0
    char pad0x1E4[4];
    D2UIWidgetStrc* pPanel;             // +0x1E8

    void Update();
};

// 0x0000000140CCB050
void Screen_140CCB050::Update()
{
    bool bFirst;
    bool bSecond;
    sub_0000000140CCADF0(&bFirst, &bSecond);
    const bool bBoth = bSecond;
    if (bFirst && bBoth)
    {
        ((Side_140CCB050*)pPanel)->SetFirst(false);
        ((Side_140CCB050*)pPanel)->SetSecond(false);
    }
    else
    {
        ((Side_140CCB050*)pPanel)->SetFirst(true);
        ((Side_140CCB050*)pPanel)->SetSecond(true);
        int nX = 0;
        if (bFirst)
            nX = nOffset;
        else if (bBoth)
            nX = -nOffset;
        D2UIWidgetStrc* const pMoved = pPanel;
        pMoved->tRect.tPosition.nX = nX - GetRectInlined_140CCB050(pMoved).tSize.nX / 2;
    }
    if (bVisible)
    {
        Child_140CCB050** ppEnd = ppChildren + nChildren;
        for (Child_140CCB050** pp = ppChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Refresh();
        }
    }
}
