// The recorded body of 0x0000000140667940, in this unit so that the compiler sees which registers and stack it uses.
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc_140667940
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc_140667940() = default;
    D2UIRectStrc_140667940(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc_140667940 tRect;                                // +0x70

    __declspec(noinline) D2UIRectStrc_140667940 GetRect() const;
};

// 0x0000000140667940
D2UIRectStrc_140667940 D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc_140667940 tParentRect = pParent->GetRect();
        return D2UIRectStrc_140667940(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }

    return tRect;
}
}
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
WidgetType* sub_0000000140CBE930();   // 0x0000000140CBE930
// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename T, WidgetType* (*pfnType)()>
__forceinline T* FindTyped(Widget* pPanel, const char* szName)
{
    if (Widget* pChild = UI_FindDescendantByName(pPanel, szName))
    {
        WidgetType* const pWanted = pfnType();
        { WidgetType* pType = pChild->GetType(); while ( pType)
        {
            if (pType == pWanted)
                return static_cast<T*>(pChild);
             pType = pType->parent;
        } }
    }
    return nullptr;
}
void sub_0000000140663BF0(void* pBuffer, void* pSource, void* pExtra);   // 0x0000000140663BF0
struct SpriteHolder_140663EB0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline void Load(const String_140035890& tName) { sub_0000000140663BF0(this, tName.pData, nullptr); }
};
struct sub_000000014066C040_Panel;
void sub_000000014066BB00(sub_000000014066C040_Panel* p);   // 0x000000014066BB00
struct ImageWidget : Widget
{
    char unk0x080[0x88 - 0x80];
    SpriteHolder_140663EB0* pSprite;        // 0x088
    char unk0x090[0x108 - 0x90];
    String_140035890 tImageName;            // 0x108
    SpriteHolder_140663EB0 tImage;          // 0x130

    __forceinline void SetImage(const String_140035890& tName)
    {
        tImageName.assign(tName.pData, tName.nSize);
        tImage.Load(tName);
        pSprite = &tImage;
        sub_000000014066BB00(reinterpret_cast<sub_000000014066C040_Panel*>(this));
    }
};
struct Image_14066DC40
{
    void SetSprite(SpriteHolder_140663EB0* pSprite);   // 0x000000014066DC40
};
struct Object;
struct OptionalInt_140CD1830
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    __forceinline OptionalInt_140CD1830() : bHasValue(false) {}
};
void sub_000000014066DD50(Object* pObject, int nFirst, int nSecond, const OptionalInt_140CD1830& tThird, const OptionalInt_140CD1830& tFourth);   // 0x000000014066DD50
struct Label_140CBECD0;
void sub_0000000140CBECD0(Label_140CBECD0* pLabel, int nState);   // 0x0000000140CBECD0
struct Context_140667470;
struct Node_140667470;
Node_140667470* sub_0000000140667470(Widget* pParent, Widget* pSource, const char* szName);   // 0x0000000140667470
// iblis: differs the third argument is the new widget's name
struct Object_1406683D0;
struct OwnedVector_140668310;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310
extern int g_0000000141D68240;   // 0x0000000141D68240

__forceinline int CompareNames(const char* a, const char* b)
{
    int nB = static_cast<unsigned char>(*++b);
    int nA = static_cast<unsigned char>(*a++);
    while (nA && nA == nB)
    {
        nA = static_cast<unsigned char>(*a++);
        nB = static_cast<unsigned char>(*b++);
    }
    return nA - nB;
}
__forceinline bool RemoveChild(Widget* pWidget, const char* szName)
{
    Widget** const ppEnd = pWidget->ppChildren + pWidget->nChildren;
    { Widget** pp = pWidget->ppChildren; while ( pp != ppEnd)
    {
        if (CompareNames((*pp)->name, szName) == 0)
        {
            sub_0000000140668310(reinterpret_cast<OwnedVector_140668310*>(&pWidget->ppChildren), reinterpret_cast<Object_1406683D0**>(pp));
            return true;
        }
         ++pp;
    } }
    return false;
}
struct Extent
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
};
struct Position
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
__forceinline Extent GetSize(const Widget* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc_140667940 tParent = reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->pParent->GetRect();
        tRect.nWidth = tParent.tSize.nX;
        tRect.nHeight = tParent.tSize.nY;
    }
    else
        tRect = pWidget->tRect;
    return reinterpret_cast<const Extent&>(tRect.nWidth);
}
__forceinline Position GetPosition(const Widget* pWidget)
{
    D2UIRectStrc tRect;
    if (pWidget->bFitToParent)
    {
        tRect.nX = 0;
        tRect.nY = 0;
    }
    else
        tRect = pWidget->tRect;
    return reinterpret_cast<const Position&>(tRect);
}
struct MiniMenuPanel : Widget
{
    char unk0x080[0x168 - 0x80];
    String_140035890 m_buttonSpriteName;    // 0x168
    String_140035890 m_backgroundName;      // 0x190
    String_140035890 m_backgroundNameWithParty;   // 0x1B8
    char unk0x1E0[4];
    int m_buttonSpacing;                    // 0x1E4
    ImageWidget* m_backgroundWidget;        // 0x1E8
    SpriteHolder_140663EB0 m_buttonSprite;  // 0x1F0

    void OnLoaded();
};

// Loads the sprites, and puts a button on the background for each thing the menu opens.
// 0x0000000140CCAAD0
void MiniMenuPanel::OnLoaded()
{
    m_buttonSprite.Load(m_buttonSpriteName);
    m_backgroundWidget = FindTyped<ImageWidget, sub_000000014066BE80>(this, "MiniBackground");
    Widget* const pTemplate = FindTyped<Widget, sub_0000000140CBE930>(this, "MiniButtonTemplate");
    if (!m_backgroundWidget || !pTemplate)
        return;
    const bool bParty = g_0000000141D68240 != 0;
    ImageWidget* const pImage = m_backgroundWidget;
    pImage->SetImage(bParty ? m_backgroundNameWithParty : m_backgroundName);
    ImageWidget* const pBackground = m_backgroundWidget;
    if (Widget* pCatcher = UI_FindDescendantByName(pBackground, "MiniClickCatcher"))
    {
        const Extent tSize = GetSize(pBackground);
        pCatcher->tRect.nWidth = tSize.nWidth;
        pCatcher->tRect.nHeight = tSize.nHeight;
    }
    const Position tPosition = GetPosition(pTemplate);
    int nX = tPosition.x;
    const int nY = tPosition.y;
    for (int i = 0; i < 8; ++i)
    {
        const int nKind = i;
        if (!bParty && nKind == 3)
            continue;
        Widget* const pButton = reinterpret_cast<Widget*>(sub_0000000140667470(m_backgroundWidget, pTemplate, "MiniButton"));
        reinterpret_cast<Image_14066DC40*>(pButton)->SetSprite(&m_buttonSprite);
        sub_000000014066DD50(reinterpret_cast<Object*>(pButton), i * 2, i * 2 + 1, OptionalInt_140CD1830(), OptionalInt_140CD1830());
        sub_0000000140CBECD0(reinterpret_cast<Label_140CBECD0*>(pButton), nKind);
        Position& tWhere = reinterpret_cast<Position&>(pButton->tRect);
        tWhere.x = nX;
        tWhere.y = nY;
        nX += GetSize(pButton).nWidth + m_buttonSpacing;
    }
    RemoveChild(this, "MiniButtonTemplate");
}
