// iblis: std:c++17
struct D2UIPointStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int x, int y) : nX(x), nY(y) {}
};
struct D2UIRectStrc
{
    D2UIPointStrc tPosition;                // 0x00
    D2UIPointStrc tSize;                    // 0x08

    D2UIRectStrc() = default;
    D2UIRectStrc(int x, int y, int w, int h) : tPosition(x, y), tSize(w, h) {}
    D2UIRectStrc(D2UIPointStrc tPos, D2UIPointStrc tExtent) : tPosition(tPos), tSize(tExtent) {}
    D2UIPointStrc GetPosition() const { return D2UIPointStrc(tPosition.nX, tPosition.nY); }
    D2UIPointStrc GetSize() const { return D2UIPointStrc(tSize.nX, tSize.nY); }
};

struct D2UIWidgetStrc
{
    virtual void Slot0();
    virtual void OnInitialize();            // +0x08

    char unk0x08[0x30 - 0x08];
    D2UIWidgetStrc* pParent;                // 0x30
    char unk0x38[0x52 - 0x38];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x70 - 0x53];
    D2UIRectStrc tRect;                     // 0x70

    D2UIRectStrc GetRect() const;           // 0x00000001405F8000

    __forceinline D2UIRectStrc GetRectInline() const
    {
        if (bFitToParent)
        {
            const D2UIRectStrc tParent = pParent->GetRect();
            return D2UIRectStrc(0, 0, tParent.tSize.nX, tParent.tSize.nY);
        }
        return tRect;
    }
    D2UIPointStrc GetSize() const { return GetRectInline().GetSize(); }
    void SetPosition(D2UIPointStrc t) { tRect.tPosition.nX = t.nX; tRect.tPosition.nY = t.nY; }
    void SetSize(D2UIPointStrc t) { tRect.tSize.nX = t.nX; tRect.tSize.nY = t.nY; }
    void SetRect(const D2UIRectStrc& tNew)
    {
        const D2UIPointStrc tPos = tNew.GetPosition();
        tRect.tPosition.nX = tPos.nX;
        tRect.tPosition.nY = tPos.nY;
        const D2UIPointStrc tExt = tNew.GetSize();
        tRect.tSize.nX = tExt.nX;
        tRect.tSize.nY = tExt.nY;
    }
};

struct Margins_140C75E80
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
    int GetWidth() const { return nLeft + nRight; }
    int GetHeight() const { return nTop + nBottom; }
};

inline D2UIRectStrc Expand(const D2UIRectStrc& tRect, const Margins_140C75E80& tMargins)
{
    return D2UIRectStrc(tRect.tPosition.nX - tMargins.nLeft, tRect.tPosition.nY - tMargins.nTop,
        tRect.tSize.nX + tMargins.nLeft + tMargins.nRight, tMargins.nBottom + tMargins.nTop + tRect.tSize.nY);
}

struct Panel_140C41180
{
    char unk0x00[0x30];
    D2UIWidgetStrc* pParent;                // 0x30
    Margins_140C75E80 tMargins;             // 0x38
    char unk0x48[0x52 - 0x48];
    bool bFitToParent;                      // 0x52
    char unk0x53[0x70 - 0x53];
    D2UIRectStrc tRect;                     // 0x70
    char unk0x80[0x88 - 0x80];
    void* pActiveBuffer;                    // 0x88
    char unk0x90[0x108 - 0x90];
    void* pSource;                          // 0x108
    void* pSourceData;                      // 0x110
    char unk0x118[0x130 - 0x118];
    char aBuffer[0x160 - 0x130];            // 0x130
    D2UIWidgetStrc* pTooltip;               // 0x160
};

struct sub_00000001405FC700_Panel;
struct Context_1405F7B30;
struct Node_1405F7B30;
struct Panel_140603A00;
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* pThis);   // 0x00000001405FC1C0
Panel_140603A00* sub_0000000140603A00(Panel_140603A00* pThis, const char* szName, void* pOwner);   // 0x0000000140603A00

struct Allocator_140C75E80
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);   // +0x08
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

inline void SelectImage(Panel_140C41180* pPanel)
{
    if (pPanel->pSourceData)
    {
        sub_00000001405F42B0(pPanel->aBuffer, pPanel->pSource, nullptr);
        pPanel->pActiveBuffer = pPanel->aBuffer;
        sub_00000001405FC1C0(reinterpret_cast<sub_00000001405FC700_Panel*>(pPanel));
    }
}

inline D2UIWidgetStrc* CreateTooltip(const char* szName, void* pOwner)
{
    void* const pMemory = reinterpret_cast<Allocator_140C75E80&>(g_0000000141998D18).Alloc(0x558, 4);
    return pMemory ? reinterpret_cast<D2UIWidgetStrc*>(sub_0000000140603A00(static_cast<Panel_140603A00*>(pMemory), szName, pOwner)) : nullptr;
}

// Selects the widget's image and gives it a tooltip that covers it and its margins.
// 0x0000000140C41180
void sub_0000000140C41180(Panel_140C41180* pPanel)
{
    SelectImage(pPanel);
    pPanel->pTooltip = CreateTooltip("Tooltip", pPanel);
    pPanel->pTooltip->SetRect(Expand(D2UIRectStrc(D2UIPointStrc(0, 0), reinterpret_cast<D2UIWidgetStrc*>(pPanel)->GetSize()), pPanel->tMargins));
    pPanel->pTooltip->OnInitialize();
    sub_00000001405F7710(reinterpret_cast<Context_1405F7B30*>(pPanel), reinterpret_cast<Node_1405F7B30*>(pPanel->pTooltip));
}
