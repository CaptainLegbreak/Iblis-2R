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
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;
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

struct sub_0000000140154A50_Node
{
    char unk0x00[0x30];
    sub_0000000140154A50_Node* pParent;                // +0x30
    char unk0x38[0x48];
    float fScale;                                      // +0x80
};

// The verified total scale, kept in this unit: a widget's own scale times its parents'.
// 0x0000000140154A50
static __declspec(noinline) float sub_0000000140154A50(sub_0000000140154A50_Node* p)
{
    return (p->pParent ? sub_0000000140154A50(p->pParent) : 1.0f) * p->fScale;
}
}

struct UI
{
    char unk0x00[0x30];
    UI* pParent;                            // 0x30
    char unk0x38[0x52 - 0x38];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x70 - 0x53];
    D2UIRectStrc tRect;                     // 0x70
    float fScale;                           // 0x80
    char unk0x84[0xB9 - 0x84];
    bool bEnabled;                          // 0xB9
};
struct DialogPanel
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x52 - 0x38];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x70 - 0x53];
    D2UIRectStrc tRect;                     // 0x70
    char unk0x80[0x220 - 0x80];
    int m_nAnchorX;                         // 0x220
    int m_nAnchorY;                         // 0x224
    int m_nAnchorHeight;                    // 0x228
    char unk0x22C[0x238 - 0x22C];
    bool m_bCentered;                       // 0x238
};
static UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
int sub_00000001400609B0();   // 0x00000001400609B0
int sub_0000000140060A40();   // 0x0000000140060A40
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4

// The verified scaling function, kept in this unit: the link knew that it keeps no pointer to the point.
// Scales a point from the 800x600 layout to the screen, keeping the aspect ratio and centring the layout on the
// wider axis.
// 0x0000000140091C90
static __declspec(noinline) void sub_0000000140091C90(int* pX, int* pY)
{
    float fScaleX = (float)sub_00000001400609B0() / (float)g_000000014189D3E0;
    float fScaleY = (float)sub_0000000140060A40() / (float)g_000000014189D3E4;
    if ((float)sub_00000001400609B0() / (float)sub_0000000140060A40() > 1.0f)
    {
        int nScaled = (int)((float)g_000000014189D3E0 * fScaleY);
        int nOffset = (sub_00000001400609B0() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleY + (float)nOffset);
        *pY = (int)((float)*pY * fScaleY);
    }
    else
    {
        int nScaled = (int)((float)g_000000014189D3E4 * fScaleX);
        int nOffset = (sub_0000000140060A40() - nScaled) / 2;
        *pX = (int)((float)*pX * fScaleX);
        *pY = (int)((float)*pY * fScaleX + (float)nOffset);
    }
}

inline D2UIRectStrc GetRectOf(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}
inline D2UIRectStrc GetUIRect(const UI* p) { if (p->bFitToParent) return D2UIRectStrc(0, 0, 0, 0); return p->tRect; }

// non-original: the point is packed by hand, as the original returned it in one register.
inline D2UIPointStrc GetPosition(const UI* p) { D2UIRectStrc t = GetUIRect(p); unsigned long long n = (unsigned int)t.tPosition.nX | ((unsigned long long)(unsigned int)t.tPosition.nY << 32); return *(const D2UIPointStrc*)&n; }
inline D2UIPointStrc GetScreenPosition() { return g_0000000141E076A8 ? GetPosition(g_0000000141E076A8) : D2UIPointStrc(0, 0); }
__forceinline float GetWidgetScale(const UI* p)
{
    return (p->pParent ? sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent) : 1.0f) * p->fScale;
}
__forceinline float GetScale() { return g_0000000141E076A8 ? GetWidgetScale(g_0000000141E076A8) : 1.0f; }

inline bool Enabled()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

inline const int& Clamp(const int& nValue, const int& nLow, const int& nHigh)
{
    return nValue < nLow ? nLow : nHigh < nValue ? nHigh : nValue;
}

inline void SetRect(DialogPanel* pPanel, const D2UIRectStrc& t) { pPanel->tRect.tPosition.nX = t.tPosition.nX; pPanel->tRect.tPosition.nY = t.tPosition.nY; pPanel->tRect.tSize.nX = t.tSize.nX; pPanel->tRect.tSize.nY = t.tSize.nY; }

inline void KeepOnScreen(DialogPanel* pPanel)
{
    int nWidth = (int)((float)sub_00000001400609B0() / GetScale());
    int nHeight = (int)((float)sub_0000000140060A40() / GetScale());
    D2UIRectStrc tRect = GetRectOf((const D2UIWidgetStrc*)pPanel);
    tRect.tPosition.nX = Clamp(tRect.tPosition.nX, 0, nWidth - tRect.tSize.nX);
    tRect.tPosition.nY = Clamp(tRect.tPosition.nY, 0, nHeight - tRect.tSize.nY);
    SetRect(pPanel, tRect);
}

// Places the dialog above its anchor point, centred on it, and keeps it on the screen.
// 0x00000001401D8830
void sub_00000001401D8830(DialogPanel* pPanel)
{
    D2UIRectStrc tRect = GetRectOf((const D2UIWidgetStrc*)pPanel);
    tRect.tPosition.nX = pPanel->m_nAnchorX;
    tRect.tPosition.nY = pPanel->m_nAnchorY - pPanel->m_nAnchorHeight;
    if (Enabled())
    {
        if (!pPanel->m_bCentered)
            sub_0000000140091C90(&tRect.tPosition.nX, &tRect.tPosition.nY);
        D2UIPointStrc tOrigin = GetScreenPosition();
        tRect.tPosition.nX -= tOrigin.nX;
        tRect.tPosition.nY -= tOrigin.nY;
        tRect.tPosition.nX = (int)((float)tRect.tPosition.nX / GetScale());
        tRect.tPosition.nY = (int)((float)tRect.tPosition.nY / GetScale());
    }
    tRect.tPosition.nX -= tRect.tSize.nX / 2;
    if (pPanel->m_bCentered)
        tRect.tPosition.nY -= tRect.tSize.nY / 2;
    SetRect(pPanel, tRect);
    KeepOnScreen(pPanel);
}
