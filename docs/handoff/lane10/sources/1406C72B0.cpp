namespace
{
namespace
{
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bVisible);
    virtual void SetEnabled(bool bEnabled);

    char _unk0x08[0x28];                    // 0x08
    D2UIWidgetStrc* pParent;                // 0x30
    char _unk0x38[0x1A];                    // 0x38
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x1D];                    // 0x53
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRectOut() const;
    __forceinline D2UIRectStrc GetRect() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParentRect = pParent->GetRectOut();
            return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
        }

        return tRect;
    }
    void SetPosition(D2UIPointStrc t) { tRect.tPosition.nX = t.nX; tRect.tPosition.nY = t.nY; }
    void SetSize(D2UIPointStrc t) { tRect.tSize.nX = t.nX; tRect.tSize.nY = t.nY; }
    __forceinline int GetX() const { if (bFitToParent) return 0; return tRect.tPosition.nX; }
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

// The body is here because the compiler of the original knew which registers it leaves alone.
// 0x0000000140667940
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRectOut() const
{
    if (bFitToParent)
    {
        return D2UIRectStrc(0, 0, pParent->tRect.tSize.nX, pParent->tRect.tSize.nY);
    }

    return tRect;
}
}

struct Widget;
void sub_0000000140674AF0(Widget* widget);   // 0x0000000140674AF0

struct Panel_1406C72B0 : D2UIWidgetStrc
{
    char unk80[0x30];                       // 0x080
    D2UIWidgetStrc tContent;                // 0x0B0

    void sub_00000001406C72B0();
};

// Centres the content widget in the panel, then lays the panel out again.
// 0x00000001406C72B0
void Panel_1406C72B0::sub_00000001406C72B0()
{
    const D2UIRectStrc tContentRect = tContent.GetRect();
    const int nHalfWidth = tContentRect.tSize.nX / 2;
    const int nHalfHeight = tContentRect.tSize.nY / 2;
    tContent.tRect.tPosition.nX = GetRect().tSize.nX / 2 - nHalfWidth;
    tContent.tRect.tPosition.nY = GetRect().tSize.nY - nHalfHeight;
    sub_0000000140674AF0(reinterpret_cast<Widget*>(this));
}
