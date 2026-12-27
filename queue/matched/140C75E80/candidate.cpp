// iblis: std:c++17
// Prepares the experience bar: selects its image, starts the counters that follow the two experience stats at the bar's
// speeds, and adds the tooltip widget, which covers the bar and its margins.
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
        // non-original: a loop without code; it only settles the register order of the tooltip's rectangle.
        for (int nOnce = 1; nOnce; --nOnce) {}
        tRect.tSize.nY = tExt.nY;
    }
};

struct Margins_140C75E80
{
    int nLeft;                              // 0x00
    int nTop;                               // 0x04
    int nRight;                             // 0x08
    int nBottom;                            // 0x0C
};

inline D2UIRectStrc Expand(const D2UIRectStrc& tRect, const Margins_140C75E80& tMargins)
{
    return D2UIRectStrc(tRect.tPosition.nX - tMargins.nLeft, tRect.tPosition.nY - tMargins.nTop,
        tRect.tSize.nX + (tMargins.nLeft + tMargins.nRight), tRect.tSize.nY + (tMargins.nTop + tMargins.nBottom));
}

struct Unit;
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
int sub_000000014020E750(Unit* pUnit, int nStat, unsigned short nLayer);   // 0x000000014020E750

inline int GetPlayerStat(int nStat)
{
    if (!sub_000000014006B290(g_PlayerIndex))
        return 0;
    return sub_000000014020E750(sub_000000014006B290(g_PlayerIndex), nStat, 0);
}

struct StatCounter_140C9D2C0
{
    int nStat;                              // 0x00
    int nMaxStat;                           // 0x04
    Unit* pUnit;                            // 0x08
    int nShown;                             // 0x10
    long long nShownTime;                   // 0x18
    int nTarget;                            // 0x20
    long long nTargetTime;                  // 0x28
    long long nDuration;                    // 0x30
    long long nDelay;                       // 0x38
    bool bEnabled;                          // 0x40

    void sub_0000000140C9D2C0();            // 0x0000000140C9D2C0

    void Start(int nStatId, int nMaxStatId, long long nTime, long long nWait, bool bOn)
    {
        // non-original: a loop without code; it only settles which of the two times is converted first.
        for (int nOnce = 1; nOnce; --nOnce) {}
        nStat = nStatId;
        nMaxStat = nMaxStatId;
        nDelay = nWait;
        bEnabled = bOn;
        nDuration = nTime;
        sub_0000000140C9D2C0();
    }
    int GetMax() const
    {
        if (sub_000000014006B290(g_PlayerIndex))
        {
            const unsigned int& nId = nMaxStat;
            return sub_000000014020E750(sub_000000014006B290(g_PlayerIndex), nId, 0);
        }
        return 0;
    }
};

struct Panel_140C75E80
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
    char aBuffer[0x158 - 0x130];            // 0x130
    float flDuration;                       // 0x158
    float flDelay;                          // 0x15C
    char unk0x160[0x190 - 0x160];
    StatCounter_140C9D2C0 tCounter;         // 0x190
    char unk0x1D8[0x1E8 - 0x1D8];
    D2UIWidgetStrc* pTooltip;               // 0x1E8
    int nMax;                               // 0x1F0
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

inline void SelectImage(Panel_140C75E80* pPanel)
{
    if (pPanel->pSourceData)
    {
        sub_00000001405F42B0(pPanel->aBuffer, pPanel->pSource, nullptr);
        pPanel->pActiveBuffer = pPanel->aBuffer;
        sub_00000001405FC1C0(reinterpret_cast<sub_00000001405FC700_Panel*>(pPanel));
    }
}

inline long long SecondsToTime(float flSeconds)
{
    return static_cast<long long>(flSeconds * 1000000000.0f);
}

inline D2UIWidgetStrc* CreateTooltip(const char* szName, void* pOwner)
{
    void* const pMemory = reinterpret_cast<Allocator_140C75E80&>(g_0000000141998D18).Alloc(0x558, 4);
    return pMemory ? reinterpret_cast<D2UIWidgetStrc*>(sub_0000000140603A00(static_cast<Panel_140603A00*>(pMemory), szName, pOwner)) : nullptr;
}

// 0x0000000140C75E80
void sub_0000000140C75E80(Panel_140C75E80* pPanel)
{
    SelectImage(pPanel);
    pPanel->tCounter.Start(10, 11, SecondsToTime(pPanel->flDuration), SecondsToTime(pPanel->flDelay), true);
    pPanel->nMax = pPanel->tCounter.GetMax();
    pPanel->pTooltip = CreateTooltip("Tooltip", pPanel);
    pPanel->pTooltip->SetRect(Expand(D2UIRectStrc(D2UIPointStrc(0, 0), reinterpret_cast<D2UIWidgetStrc*>(pPanel)->GetSize()), pPanel->tMargins));
    pPanel->pTooltip->OnInitialize();
    sub_00000001405F7710(reinterpret_cast<Context_1405F7B30*>(pPanel), reinterpret_cast<Node_1405F7B30*>(pPanel->pTooltip));
}
