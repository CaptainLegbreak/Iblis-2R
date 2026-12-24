#include <cstring>
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x00000001400649B0
inline unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_00000001400649B0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
struct HashedName
{
    unsigned long long nHash;               // 0x00

    __forceinline HashedName(const char* szName) : nHash(sub_00000001400649B0(szName, 0xCBF29CE484222325ull)) {}
};
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001406577E0
// A message to a panel: the panel's name, the message's name and its data.
struct MessageData
{
    unsigned long long nPanel;              // 0x00
    unsigned long long nMessage;            // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    __forceinline MessageData() : nPanel(0), nMessage(0), pData(nullptr), bDefault(true) {}
    template <class T>
    __forceinline MessageData(HashedName tPanel, HashedName tMessage, const T& tData) : pData(nullptr)
    {
        nPanel = tPanel.nHash;
        nMessage = tMessage.nHash;
        bDefault = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), &tData, sizeof(T));
    }
};
struct Message : MessageData
{
    __forceinline Message(HashedName tPanel, HashedName tMessage)
    {
        nPanel = tPanel.nHash;
        nMessage = tMessage.nHash;
    }
    template <class T>
    __forceinline const Message& Set(const T& tData)
    {
        bDefault = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), &tData, sizeof(T));
        return *this;
    }
    __forceinline Message() {}
    template <class T>
    __forceinline Message(HashedName tPanel, HashedName tMessage, const T& tData) : MessageData(tPanel, tMessage, tData) {}
    __forceinline ~Message() { Free(pData); }
    static __forceinline void Free(void* pMemory)
    {
        if (pMemory)
            (&g_0000000141A87F18)->Free(pMemory);
    }
    // Takes over what a message without an owner has.
    __forceinline void Take(const MessageData& tOther)
    {
        // the two names are copied as the pair of hashes they are
        for (int i = 0; i < 2; ++i)
            (&nPanel)[i] = (&tOther.nPanel)[i];
        void* const pOld = pData;
        pData = tOther.pData;
        Free(pOld);
        bDefault = tOther.bDefault;
    }
};
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_00000001404C3C50(&tKey); }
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
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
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
struct TextBoxWidget : Widget
{
    char unk0x80[0x88 - 0x80];
    String_140035890 tText;                 // 0x88

    void sub_00000001406770C0();   // 0x00000001406770C0
    // iblis: differs the class is named after the widget here
    __forceinline void SetText(const StringView& tNew)
    {
        tText.assign(tNew.pData, tNew.nSize);
        sub_00000001406770C0();
    }
};
struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50
struct Holder_14019B7E0;
struct Entry_14019B7E0;
void sub_000000014019B7E0(Holder_14019B7E0* pHolder, Entry_14019B7E0* pSource);   // 0x000000014019B7E0
struct ToggleButtonWidget : Widget
{
    __forceinline void SetToggled(bool bToggled) { sub_000000014067BB50(reinterpret_cast<Object*>(this), bToggled); }
    __forceinline void SetMessage(const Message& tMessage)
    {
        sub_000000014019B7E0(reinterpret_cast<Holder_14019B7E0*>(this), reinterpret_cast<Entry_14019B7E0*>(const_cast<Message*>(&tMessage)));
    }
};
struct ChroniclePanel
{
    char unk0x000[0x190];
    Widget* pActive;                        // 0x190
};
struct UI
{
    char unk0x00[0xD0];
    ChroniclePanel* group;                  // 0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// One line of the chronicle's list.
struct ChronicleItem
{
    unsigned char nState;                   // 0x000
    char unk0x001[0x34 - 0x01];
    bool n034;                              // 0x034
    char unk0x035[0x1DC - 0x35];
    int nKind;                              // 0x1DC
    bool bIdentified;                       // 0x1E0
    bool bExpanded;                         // 0x1E1
};
struct ChronicleItemListItem : Widget
{
    char unk0x080[0x830 - 0x80];
    bool m_b830;                            // 0x830
    Widget* m_activeItemBgImage;            // 0x838
    Widget* m_p840;                         // 0x840
    Widget* m_p848;                         // 0x848
    TextBoxWidget* m_activeItemNameText;    // 0x850
    Widget* m_p858;                         // 0x858
    Widget* m_p860;                         // 0x860
    Widget* m_p868;                         // 0x868
    Widget* m_p870;                         // 0x870
    Widget* m_p878;                         // 0x878
    Widget* m_p880;                         // 0x880
    Widget* m_p888;                         // 0x888
    ToggleButtonWidget* m_expandItemToggle;   // 0x890
    char unk0x898[0x8B8 - 0x898];
    int m_kind;                             // 0x8B8

    __forceinline void Reset();
    void SetItem(const ChronicleItem* pItem);
};
bool sub_0000000140CB5620(ChronicleItemListItem* pThis, Widget* pRoot, bool bDetails);   // 0x0000000140CB5620
// iblis: differs the member function of this widget, seen through the type this unit names
void sub_0000000140CB5100(ChronicleItemListItem* pThis, const ChronicleItem* pItem);   // 0x0000000140CB5100
struct Object_140CB4C00;
void sub_0000000140CB4C00(Object_140CB4C00* pObject);   // 0x0000000140CB4C00

// Hides every kind of line and forgets the one that was shown.
__forceinline void ChronicleItemListItem::Reset()
{
    if (m_expandItemToggle)
    {
        m_expandItemToggle->SetVisible(false);
        m_expandItemToggle->SetEnabled(false);
        m_expandItemToggle->SetToggled(false);
    }
    if (m_p888)
    {
        m_p888->SetVisible(false);
        m_p888->SetEnabled(false);
    }
    if (m_p870)
    {
        m_p870->SetVisible(false);
        m_p870->SetEnabled(false);
    }
    if (m_p868)
    {
        m_p868->SetVisible(false);
        m_p868->SetEnabled(false);
    }
    if (m_p880)
    {
        m_p880->SetVisible(false);
        m_p880->SetEnabled(false);
    }
    if (m_p878)
    {
        m_p878->SetVisible(false);
        m_p878->SetEnabled(false);
    }
    m_activeItemBgImage = nullptr;
    m_p840 = nullptr;
    m_p848 = nullptr;
    m_activeItemNameText = nullptr;
    m_p858 = nullptr;
    m_p860 = nullptr;
}

// Shows an item, a set or a set's item in this line of the chronicle.
// 0x0000000140CB4D30
void ChronicleItemListItem::SetItem(const ChronicleItem* pItem)
{
    Reset();
    m_b830 = false;
    bool allIdentified = true;
    if (pItem->nKind == 0)
    {
        m_activeItemBgImage = m_p888;
        m_activeItemNameText = FindTyped<TextBoxWidget, sub_0000000140675C90>(m_activeItemBgImage, "ItemSlotText");
        if (m_expandItemToggle)
        {
            m_expandItemToggle->SetVisible(true);
            m_expandItemToggle->SetEnabled(true);
            m_expandItemToggle->SetToggled(pItem->bExpanded);
            ToggleButtonWidget* const pToggle = m_expandItemToggle;
            pToggle->SetMessage(Message("ChronicleListPanelMessage", "ExpandItemList", pItem->n034));
        }
    }
    else if (pItem->nKind == 1)
    {
        m_activeItemBgImage = pItem->bIdentified ? m_p870 : m_p868;
        allIdentified = sub_0000000140CB5620(this, m_activeItemBgImage, pItem->bIdentified);
    }
    else if (pItem->nKind == 2)
    {
        m_activeItemBgImage = pItem->bIdentified ? m_p880 : m_p878;
        allIdentified = sub_0000000140CB5620(this, m_activeItemBgImage, pItem->bIdentified);
    }
    if (!m_activeItemBgImage || !allIdentified)
        return;
    m_kind = pItem->nKind;
    m_activeItemBgImage->SetEnabled(true);
    m_activeItemBgImage->SetVisible(true);
    m_activeItemNameText->SetEnabled(true);
    m_activeItemNameText->SetVisible(true);
    if (!pItem->bIdentified && pItem->nState == 2)
    {
        TextBoxWidget* const pText = m_activeItemNameText;
        const char* const szText = Localize({ "HiddenChronicleEntry", 20 });
        pText->SetText({ szText, *szText ? strlen(szText) : 0 });
    }
    sub_0000000140CB5100(this, pItem);
    if (g_0000000141EF6910->group->pActive == this)
        sub_0000000140CB4C00(reinterpret_cast<Object_140CB4C00*>(this));
    SetEnabled(true);
}
