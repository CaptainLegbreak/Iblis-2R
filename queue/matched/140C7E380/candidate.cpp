struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_00000001400376C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    ~String_00000001400376C0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
String_00000001400376C0 sub_0000000140B4AD00(int nValue);   // 0x0000000140B4AD00
// iblis: differs the string comes back by value, through a hidden pointer
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
namespace
{
// The link knew which registers this one leaves alone.
struct D2UIPointStrc { int nX, nY; D2UIPointStrc() = default; D2UIPointStrc(int x, int y) : nX(x), nY(y) {} };
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                      // 0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                     // 0x70

    __declspec(noinline) D2UIRectStrc GetRect() const;   // 0x00000001405F8000
};
// 0x00000001405F8000
__declspec(noinline) D2UIRectStrc D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc parent = pParent->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return tRect;
}
}
void sub_00000001406075F0(D2UIWidgetStrc* pWidget);   // 0x00000001406075F0
struct Tabs_140C7E380
{
    char pad000[0x5C4];
    int nCount;                             // 0x5C4
};
struct Panel_140C7E380
{
    char pad000[0x190];
    Tabs_140C7E380* pTabs;                   // 0x190
    TextBoxWidget* pText;                   // 0x198
    char pad1A0[8];
    D2UIWidgetStrc* pButton;                // 0x1A8
    int nGap;                               // 0x1B0
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

inline void SetText(TextBoxWidget* pTextBox, const String_00000001400376C0& tText)
{
    pTextBox->tText.assign(tText.pData, tText.nSize);
    pTextBox->sub_0000000140607800();
}
inline D2UIRectStrc GetRect_140C7E380(const D2UIWidgetStrc* p)
{
    if (p->bFitToParent) { const D2UIRectStrc t = p->pParent->GetRect(); return D2UIRectStrc(0, 0, t.tSize.nX, t.tSize.nY); } return p->tRect;
}

inline int GetWidth(const D2UIWidgetStrc* p) { return GetRect_140C7E380(p).tSize.nX; }
inline void SetWidth(D2UIWidgetStrc* p, int n) { p->tRect.tSize.nX = n; }
// Writes the count into the text and makes the button as wide as it.
// 0x0000000140C7E380
void sub_0000000140C7E380(Panel_140C7E380* pPanel)
{
    TextBoxWidget* pText = pPanel->pText;
    if (pText)
    {
        SetText(pText, sub_0000000140B4AD00(pPanel->pTabs->nCount));
        if (pPanel->pButton && g_0000000141DCF25F)
        {
            sub_00000001406075F0(reinterpret_cast<D2UIWidgetStrc*>(pPanel->pText));
            const D2UIWidgetStrc* pWidget = reinterpret_cast<D2UIWidgetStrc*>(pPanel->pText);
            D2UIWidgetStrc* pButton = pPanel->pButton;
            const D2UIPointStrc tSize = GetRect_140C7E380(pWidget).tSize; pButton->tRect.tSize.nX = pPanel->nGap + tSize.nX;
        }
    }
}
