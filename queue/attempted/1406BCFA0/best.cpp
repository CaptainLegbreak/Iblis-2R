// iblis: std:c++17

static __forceinline int VanishingLoop(int n) { int r = 0; for (int i = 0; i < n; ++i) r += i; return r; }
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc
{
    virtual void V00();
    virtual void V08();
    virtual void Refresh();                 // +0x10
    virtual void V18();
    virtual void V20();
    virtual void V28();
    virtual void V30();
    virtual void V38();
    virtual void V40();
    virtual void V48();
    virtual void SetShown(bool bShown);     // +0x50
    char _unk0x08[0x28];
    D2UIWidgetStrc* pParent;                // +0x30
    char _unk0x38[0x18];
    bool bFlag50;                           // +0x50
    bool bVisible;                          // +0x51
    bool bFitToParent;                      // +0x52
    char _unk0x53[0x5];
    D2UIWidgetStrc** ppChildren;            // +0x58
    unsigned long long nChildren;           // +0x60
    char _unk0x68[0x8];
    D2UIRectStrc tRect;                     // +0x70
    float fScale;                           // +0x80
    __declspec(noinline)
    D2UIRectStrc GetRect()const; // 0x0000000140667940
};
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
__forceinline D2UIRectStrc RectOf(const D2UIWidgetStrc* p, bool bFit){if(bFit){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
__forceinline D2UIRectStrc InlineRect(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
}

static __forceinline const int& Clamp_1406BCFA0(const int& nValue, const int& nMin, const int& nMax)
{
    if (nValue < nMin)
        return nMin;
    return nMax < nValue ? nMax : nValue;
}

// A frame around its first child: places the child inside the padding and takes the child's scaled size,
// kept between a minimum and a maximum, plus the padding.
struct Frame_1406BCFA0 : D2UIWidgetStrc
{
    int nPadTop;                            // +0x88
    int nPadBottom;                         // +0x8C
    int nPadLeft;                           // +0x90
    int nPadRight;                          // +0x94
    int nMinWidth;                          // +0x98
    int nMaxWidth;                          // +0x9C
    int nMinHeight;                         // +0xA0
    int nMaxHeight;                         // +0xA4

    void Layout();
};

// 0x00000001406BCFA0
void Frame_1406BCFA0::Layout()
{
    if (bFlag50)
    {
        for (D2UIWidgetStrc **pp = ppChildren, **ppEnd = ppChildren + nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bFlag50)
                (*pp)->Refresh();
        }
    }
    if (ppChildren[0]->bVisible)
    {
        SetShown(true);
        D2UIPointStrc tPos;
        tPos.nX = nPadLeft;
        D2UIWidgetStrc* o_pChild = ppChildren[0];
        D2UIWidgetStrc*& pChild = o_pChild;
        tPos.nY = nPadTop;
        const float fScale = pChild->fScale;
            // non-original: a loop that vanishes; it only changes how the optimizer orders what is around it
            if (VanishingLoop(0)) *reinterpret_cast<volatile char*>(3) = 0;
        pChild->tRect.tPosition.nX = tPos.nX;
        pChild->tRect.tPosition.nY = tPos.nY;
        bool o_bFit = pChild->bFitToParent;
        bool& bFit = o_bFit;
        const int nWidth = (int)(RectOf(pChild, bFit).tSize.nX * fScale);
        const int nHeight = (int)(RectOf(pChild, bFit).tSize.nY * fScale);
        tRect.tSize.nX = nPadRight + nPadLeft + Clamp_1406BCFA0(nWidth, nMinWidth, nMaxWidth);
        tRect.tSize.nY = nPadBottom + nPadTop + Clamp_1406BCFA0(nHeight, nMinHeight, nMaxHeight);
    }
    else
    {
        SetShown(false);
    }
}
