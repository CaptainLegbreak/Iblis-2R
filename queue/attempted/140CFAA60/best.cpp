struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline String_140035890(const String_140035890& tOther);
    __forceinline void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
    __forceinline bool IsEmpty() const { return !nSize; }
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct D2UIRectStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // +0x30
    virtual void OnDeactivate();            // +0x38
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    const char* name;                       // 0x08
    char unk0x10[0x30 - 0x10];
    Widget* pParent;                        // 0x30
    char unk0x38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                      // 0x52
    char unk0x53[5];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60
    char unk0x68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
WidgetType* sub_000000014066E1E0();   // 0x000000014066E1E0
WidgetType* sub_000000014067BD20();   // 0x000000014067BD20
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename T, WidgetType* (*pfnType)()>
__forceinline T* FindTyped(Widget* pPanel, const char* szName)
{
    if (Widget* pChild = UI_FindDescendantByName(pPanel, szName))
    {
        WidgetType* const pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return static_cast<T*>(pChild);
        }
    }
    return nullptr;
}
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct Size_140663EB0
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04

    Size_140663EB0() : nWidth(0), nHeight(0) {}
};
struct SpriteHolder_140663EB0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    Size_140663EB0 GetFrameSize(int nDirection) const;   // 0x0000000140663EB0
};
struct AttributeStats
{
    int nValueStat;                         // 0x00
    int nMaxValueStat;                      // 0x04
    char unk0x08[0x28 - 0x08];
};
extern const AttributeStats g_00000001416B2DD0[2];   // 0x00000001416B2DD0

struct Nanoseconds
{
    long long n;
};
struct Slider_140D20080;
void sub_0000000140D1FED0(Slider_140D20080* pSlider);   // 0x0000000140D1FED0
// A stat shown as a moving value.
struct InterpolatedStat
{
    int m_valueStat;                        // 0x00
    int m_maxValueStat;                     // 0x04
    char unk0x08[0x30 - 0x08];
    long long m_changeTime;                 // 0x30
    long long m_delayTime;                  // 0x38
    bool m_oneWay;                          // 0x40

    __forceinline void Init(int valueStat, int maxValueStat, Nanoseconds nChangeTime, Nanoseconds nDelayTime, bool bOneWay)
    {
        m_valueStat = valueStat;
        m_maxValueStat = maxValueStat;
        m_changeTime = nChangeTime.n;
        m_delayTime = nDelayTime.n;
        m_oneWay = bOneWay;
        sub_0000000140D1FED0(reinterpret_cast<Slider_140D20080*>(this));
    }
};
__forceinline Nanoseconds SecondsToNanoseconds(float fSeconds)
{
    const Nanoseconds t = { static_cast<long long>(fSeconds * 1000000000.0f) };
    return t;
}

struct AttributeBallWidget : Widget
{
    char unk0x080[0x558 - 0x80];
    int m_attribute;                        // 0x558
    char unk0x55C[0x564 - 0x55C];
    float m_changeSeconds;                  // 0x564
    float m_delaySeconds;                   // 0x568
    bool m_oneWay;                          // 0x56C
    String_140035890 m_textName;            // 0x570
    String_140035890 m_spriteName;          // 0x598
    SpriteHolder_140663EB0 m_sprite;        // 0x5C0
    InterpolatedStat m_stat;                // 0x5D0
    Widget* m_textDisplayWidget;            // 0x618
    char unk0x620[0x630 - 0x620];
    Widget* m_ballImage;                    // 0x630
    Widget* m_edgeImage;                    // 0x638
    int m_edgeTop;                          // 0x640

    __forceinline const AttributeStats& GetStats() const { return g_00000001416B2DD0[m_attribute]; }
    void OnLoaded();
};
struct WantedType
{
    WidgetType* p;

    __forceinline bool IsBaseOf(WidgetType* pType) const
    {
        for (; pType; pType = pType->parent)
        {
            if (pType == p)
                return true;
        }
        return false;
    }
};
__forceinline bool IsPanel(Widget* pWidget)
{
    if (!pWidget)
        return false;
    const WantedType tWanted = { sub_000000014066E1E0() };
    return tWanted.IsBaseOf(pWidget->GetType());
}
// The panel a widget is on.
__forceinline Widget* GetPanel(Widget* pWidget)
{
    // non-original: the panel is held in a class of one member, which settles its register
    struct Held { Widget* p; } tPanel;
    tPanel.p = pWidget->pParent;
    while (!IsPanel(tPanel.p))
        tPanel.p = tPanel.p->pParent;
    return tPanel.p;
}
struct Position
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Rect
{
    Position tPosition;                     // 0x00
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};
// A widget that fills its parent stands at the parent's corner.
__forceinline Position GetPosition(const Widget* pWidget)
{
    Rect tRect;
    if (pWidget->bFitToParent)
    {
        tRect.tPosition.x = 0;
        tRect.tPosition.y = 0;
        const Position t = tRect.tPosition;
        return t;
    }
    tRect = reinterpret_cast<const Rect&>(pWidget->tRect);
    const Position t = tRect.tPosition;
    return t;
}
struct Extent
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
};
__forceinline void SetSize(Widget* pWidget, Extent tSize)
{
    pWidget->tRect.nWidth = tSize.nWidth;
    pWidget->tRect.nHeight = tSize.nHeight;
}

// Loads the ball's sprite, starts following its stat and finds the text and images that go with it.
// 0x0000000140CFAA60
void AttributeBallWidget::OnLoaded()
{
    if (m_spriteName.nSize)
    {
        sub_0000000140663BF0(&m_sprite, m_spriteName.pData, nullptr);
        SetSize(this, reinterpret_cast<const Extent&>(static_cast<const Size_140663EB0&>(m_sprite.GetFrameSize(0))));
    }
    InterpolatedStat& tStat = m_stat;
    const bool bOneWay = m_oneWay;
    tStat.Init(GetStats().nValueStat, GetStats().nMaxValueStat, SecondsToNanoseconds(m_changeSeconds), SecondsToNanoseconds(m_delaySeconds), bOneWay);
    if (!m_textName.IsEmpty())
    {
        const String_140035890 tName(m_textName);
        m_textDisplayWidget = FindTyped<Widget, sub_0000000140675C90>(this, tName.pData);
        if (!m_textDisplayWidget)
        {
            m_textDisplayWidget = FindTyped<Widget, sub_0000000140675C90>(GetPanel(this), tName.pData);
            if (!m_textDisplayWidget)
            {
                m_textName.Clear();
            }
        }
    }
    m_ballImage = FindTyped<Widget, sub_000000014067BD20>(this, "BallImage");
    m_edgeImage = FindTyped<Widget, sub_000000014066BE80>(this, "EdgeImage");
    if (m_edgeImage)
        m_edgeTop = GetPosition(m_edgeImage).y;
}
