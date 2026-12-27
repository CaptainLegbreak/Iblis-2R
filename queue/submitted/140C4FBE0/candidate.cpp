// The recorded body of 0x00000001405F8000, in this unit so that the compiler sees which registers and stack it uses.
namespace
{
struct D2UIPointStrc
{
    int nX;                                            // +0x00
    int nY;                                            // +0x04

    D2UIPointStrc() = default;
    D2UIPointStrc(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};

struct D2UIRectStrc_1405F8000
{
    D2UIPointStrc tPosition;                           // +0x00
    D2UIPointStrc tSize;                               // +0x08

    D2UIRectStrc_1405F8000() = default;
    D2UIRectStrc_1405F8000(int nX, int nY, int nWidth, int nHeight) : tPosition(nX, nY), tSize(nWidth, nHeight) {}
};

struct D2UIWidgetStrc
{
    char _unk0x00[0x30];
    D2UIWidgetStrc* pParent;                           // +0x30
    char _unk0x38[0x1A];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc_1405F8000 tRect;                                // +0x70

    __declspec(noinline) D2UIRectStrc_1405F8000 GetRect() const;
};

// 0x00000001405F8000
D2UIRectStrc_1405F8000 D2UIWidgetStrc::GetRect() const
{
    if (bFitToParent)
    {
        const D2UIRectStrc_1405F8000 tParentRect = pParent->GetRect();
        return D2UIRectStrc_1405F8000(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        pData[0] = '\0';
    }
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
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
struct Widget;
struct WidgetVector
{
    Widget** pData;
    unsigned long long nSize;
    Widget** begin() { return pData; }
    Widget** end() { return pData + nSize; }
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
    WidgetVector tChildren;                 // 0x58
    char unk0x68[0x70 - 0x68];
    D2UIRectStrc tRect;                     // 0x70
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same objects under the type names this unit uses
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
WidgetType* sub_0000000140C43750();   // 0x0000000140C43750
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
void sub_00000001405F42B0(void* pBuffer, void* pSource, void* pExtra);   // 0x00000001405F42B0
struct SpriteHolder_1405F4570
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08

    __forceinline void Load(const String_1400357E0& tName) { sub_00000001405F42B0(this, tName.pData, nullptr); }
};
struct sub_00000001405FC700_Panel;
void sub_00000001405FC1C0(sub_00000001405FC700_Panel* p);   // 0x00000001405FC1C0
struct ImageWidget : Widget
{
    char unk0x080[0x88 - 0x80];
    SpriteHolder_1405F4570* pSprite;        // 0x088
    char unk0x090[0x108 - 0x90];
    String_1400357E0 tImageName;            // 0x108
    SpriteHolder_1405F4570 tImage;          // 0x130

    __forceinline void SetImage(const String_1400357E0& tName)
    {
        tImageName.assign(tName.pData, tName.nSize);
        tImage.Load(tName);
        pSprite = &tImage;
        sub_00000001405FC1C0(reinterpret_cast<sub_00000001405FC700_Panel*>(this));
    }
};
struct Image_1405FE300
{
    void SetSprite(SpriteHolder_1405F4570* pSprite);   // 0x00000001405FE300
};
struct Object;
struct OptionalInt_140C567B0
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04

    __forceinline OptionalInt_140C567B0() : bHasValue(false) {}
};
void sub_00000001405FE410(Object* pObject, int nFirst, int nSecond, const OptionalInt_140C567B0& tThird, const OptionalInt_140C567B0& tFourth);   // 0x00000001405FE410
struct Label_140C43AF0;
void sub_0000000140C43AF0(Label_140C43AF0* pLabel, int nState);   // 0x0000000140C43AF0
struct Context_1405F7B30;
struct Node_1405F7B30;
Node_1405F7B30* sub_00000001405F7B30(Widget* pParent, Widget* pSource, const char* szName);   // 0x00000001405F7B30
// iblis: differs the third argument is the new widget's name
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0
extern int g_0000000141C7909C;   // 0x0000000141C7909C

__forceinline int CompareName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            break;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft - nRight;
}
__forceinline bool IsSameName(const char* szLeft, const char* szRight) { return CompareName(szLeft, szRight) == 0; }
__forceinline bool RemoveChild(WidgetVector& tChildren, const char* szName)
{
    Widget** const ppEnd = tChildren.end();
    for (Widget** pp = tChildren.begin(); pp != ppEnd; ++pp)
    {
        if (IsSameName((*pp)->name, szName))
        {
            sub_00000001405F89D0(reinterpret_cast<OwnedVector_1405F89D0*>(&tChildren), reinterpret_cast<Object_1405F8A90**>(pp));
            return true;
        }
    }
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
        const D2UIRectStrc_1405F8000 tParent = reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->pParent->GetRect();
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
    String_1400357E0 m_buttonSpriteName;    // 0x168
    String_1400357E0 m_backgroundName;      // 0x190
    String_1400357E0 m_backgroundNameWithParty;   // 0x1B8
    char unk0x1E0[4];
    int m_buttonSpacing;                    // 0x1E4
    ImageWidget* m_backgroundWidget;        // 0x1E8
    SpriteHolder_1405F4570 m_buttonSprite;  // 0x1F0

    void OnLoaded();
};

// Loads the sprites, and puts a button on the background for each thing the menu opens.
// 0x0000000140C4FBE0
void MiniMenuPanel::OnLoaded()
{
    m_buttonSprite.Load(m_buttonSpriteName);
    m_backgroundWidget = FindTyped<ImageWidget, sub_00000001405FC540>(this, "MiniBackground");
    Widget* const pTemplate = FindTyped<Widget, sub_0000000140C43750>(this, "MiniButtonTemplate");
    if (!m_backgroundWidget || !pTemplate)
        return;
    const bool bParty = g_0000000141C7909C != 0;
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
        Widget* const pButton = reinterpret_cast<Widget*>(sub_00000001405F7B30(m_backgroundWidget, pTemplate, "MiniButton"));
        reinterpret_cast<Image_1405FE300*>(pButton)->SetSprite(&m_buttonSprite);
        sub_00000001405FE410(reinterpret_cast<Object*>(pButton), i * 2, i * 2 + 1, OptionalInt_140C567B0(), OptionalInt_140C567B0());
        sub_0000000140C43AF0(reinterpret_cast<Label_140C43AF0*>(pButton), nKind);
        Position& tWhere = reinterpret_cast<Position&>(pButton->tRect);
        tWhere.x = nX;
        tWhere.y = nY;
        nX += GetSize(pButton).nWidth + m_buttonSpacing;
    }
    RemoveChild(tChildren, "MiniButtonTemplate");
}
