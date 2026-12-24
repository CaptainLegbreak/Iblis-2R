// non-original: local class linkage, as in the verified GetRect unit (0x140154A90).
namespace {
struct D2UIPointStrc { int nX, nY; D2UIPointStrc() = default; D2UIPointStrc(int x, int y) : nX(x), nY(y) {} };
struct D2UIRectStrc { D2UIPointStrc tPosition, tSize; D2UIRectStrc() = default; D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {} };
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;            // 0x30
    char _unk0x38[0x1a];
    bool bFitToParent;                  // 0x52
    char _unk0x53[0x1d];
    D2UIRectStrc tRect;                 // 0x70
    float fScale;                       // 0x80
    char _unk0x84[0x4];

    __declspec(noinline)
    D2UIRectStrc GetRect() const;
};

// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc parent = pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return tRect;
}

// non-original: the call-site copy of GetRect at the original's LTCG inline level.
__forceinline D2UIRectStrc InlineRect_140CCBED0(const D2UIWidgetStrc* p)
{
    if (p->bFitToParent)
    {
        const D2UIRectStrc parent = p->pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return p->tRect;
}

struct D2UIScrollStrc : D2UIWidgetStrc
{
    char _unk0x88[0xC0 - 0x88];
    float fC0;                          // 0xC0
    char _unk0xC4[0xF8 - 0xC4];
    D2UIWidgetStrc tThumb;              // 0xF8

    float sub_0000000140CCBED0() const;
};

// 0x0000000140CCBED0
float D2UIScrollStrc::sub_0000000140CCBED0() const
{
    const int nOwnHeight = InlineRect_140CCBED0(this).tSize.nY;
    const int nThumbHeight = InlineRect_140CCBED0(&tThumb).tSize.nY;
    return (fC0 - nOwnHeight * 0.5f) / nThumbHeight;
}
}
