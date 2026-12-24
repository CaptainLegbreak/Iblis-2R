// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
namespace
{
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a fitToParent widget has its parent's size at the origin, any other one its own position and size.
// 0x00000001405F8000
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
}
__forceinline D2UIRectStrc InlineRect_140641560(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}

// A list entry: a widget with its layout calls.
struct Entry_140641560
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18(); virtual void Slot20();
    virtual void Slot28(); virtual void Slot30(); virtual void Slot38(); virtual void Slot40();
    virtual void Layout(int nFlags);        // 0x48
    virtual void Refresh(int nFlags);       // 0x50

    char unk08[0x68];
    D2UIRectStrc tRect;                     // 0x70
};

struct List_140641560
{
    char unk000[0xD0];
    D2UIWidgetStrc* pFrame;                 // 0x0D0
    D2UIWidgetStrc* pContent;               // 0x0D8
    char unk0E0[0x3C];
    bool b11C;                              // 0x11C
    char unk11D[0xAF];
    int n1CC;                               // 0x1CC
    Entry_140641560** ppEntries;            // 0x1D0
    unsigned long long nEntries;            // 0x1D8
    char unk1E0[0x10];
    void* p1F0;                             // 0x1F0

    void ResetLayout();
};

// Puts every entry back at the frame's origin with no size and lays it out again, then empties the content's rect.
// 0x0000000140641560
void List_140641560::ResetLayout()
{
    p1F0 = nullptr;
    n1CC = 0;
    b11C = false;
    for (int i = 0; i < nEntries; ++i)
    {
        Entry_140641560* pEntry = ppEntries[i];
        D2UIRectStrc tFrame = InlineRect_140641560(pFrame);
        pEntry->tRect.tPosition = tFrame.tPosition;
        pEntry->tRect.tSize = D2UIPointStrc(0, 0);
        pEntry->Layout(0);
        pEntry->Refresh(0);
    }
    pContent->tRect.tPosition = D2UIPointStrc(0, 0);
    pContent->tRect.tSize = D2UIPointStrc(0, 0);
}
