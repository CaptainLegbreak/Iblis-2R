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

    __forceinline MessageData(HashedName tPanel, HashedName tMessage) : pData(nullptr)
    {
        nPanel = tPanel.nHash;
        nMessage = tMessage.nHash;
    }
    template <class T>
    __forceinline void Set(const T& tData)
    {
        bDefault = false;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), &tData, sizeof(T));
    }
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

    __forceinline StringView() : pData(""), nSize(0) {}
    __forceinline StringView(const char* szText) : pData(szText), nSize(*szText ? strlen(szText) : 0) {}
};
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
    __forceinline explicit String_140035890(const StringView& tText);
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
__forceinline String_140035890::String_140035890(const StringView& tText)
{
    sub_000000014005CDA0(this, tText.pData, tText.nSize);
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
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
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
    char unk0x080[0x88 - 0x80];
    String_140035890 tText;                 // 0x088
    char unk0x0B0[0x1F7 - 0xB0];
    bool m_isTruncated;                     // 0x1F7

    void sub_00000001406770C0();   // 0x00000001406770C0
    // iblis: differs the class is named after the widget here
    __forceinline void SetText(const char* szText)
    {
        tText.assign(szText, *szText ? strlen(szText) : 0);
        sub_00000001406770C0();
    }
};
struct ButtonWidget : Widget
{
    char unk0x080[0x558 - 0x80];
    Message m_onClickMessage;               // 0x558
    char unk0x578[0x9E0 - 0x578];
    String_140035890 m_tooltip;             // 0x9E0
};
struct Panel_140D08B40;
const char* sub_0000000140D0B2A0(int nAction);   // 0x0000000140D0B2A0

// What a click on a binding's button asks for.
struct StartBinding
{
    int nAction;                            // 0x00
    int nRow;                               // 0x04
    bool bPrimary;                          // 0x08

    __forceinline StartBinding(const int& a, const int& b, bool c) : nAction(a), nRow(b), bPrimary(c) {}
    __forceinline StartBinding(const StartBinding& t) : nAction(t.nAction), nRow(t.nRow), bPrimary(t.bPrimary) {}
};
struct KeyBindingItemWidget : Widget
{
    char unk0x080[0x5A0 - 0x80];
    int m_action;                           // 0x5A0
    Panel_140D08B40* m_panel;               // 0x5A8
    TextBoxWidget* m_nameText;              // 0x5B0

    void SetBinding(Panel_140D08B40* pPanel, int nRow, int nAction);
};
__forceinline MessageData StartBindingMessage(const int& nAction, const int& nRow, bool bPrimary)
{
    const HashedName tPanel("KeyBindingPanelMessage");
    const HashedName tMessage("StartBinding");
    MessageData tResult(tPanel, tMessage);
    tResult.Set(StartBinding(nAction, nRow, bPrimary));
    return tResult;
}

// non-original: stands for inlined code of the original that has a small byte buffer the compiler drops again. With such a
// buffer the function is laid out as if it needed a stack cookie, which keeps the parameters' home slots and registers free.
__forceinline void DroppedBuffer_140D0BD60(int n, int m)
{
    char aBuffer[16];
    aBuffer[n & 15] = static_cast<char>(m);
}

// Gives the row its action: what its two buttons send, and its name with a tooltip when the name doesn't fit.
// 0x0000000140D0BD60
void KeyBindingItemWidget::SetBinding(Panel_140D08B40* pPanel, int nRow, int nAction)
{
    DroppedBuffer_140D0BD60(nRow, nAction);
    m_panel = pPanel;
    m_action = nAction;
    ButtonWidget* const pPrimary = FindTyped<ButtonWidget, sub_000000014066C0A0>(this, "PrimaryKeyButton");
    ButtonWidget* const pSecondary = FindTyped<ButtonWidget, sub_000000014066C0A0>(this, "SecondaryKeyButton");
    pPrimary->m_onClickMessage.Take(StartBindingMessage(nAction, nRow, true));
    pSecondary->m_onClickMessage.Take(StartBindingMessage(nAction, nRow, false));
    const char* const szName = sub_0000000140D0B2A0(m_action);
    bool bTruncated = false;
    if (m_nameText)
    {
        m_nameText->SetText(szName);
        bTruncated = m_nameText->m_isTruncated;
    }
    if (ButtonWidget* pWrapper = FindTyped<ButtonWidget, sub_000000014066C0A0>(this, "BindingNameWrapper"))
    {
        {
            const String_140035890 tTooltip(bTruncated ? StringView(szName) : StringView());
            pWrapper->m_tooltip.assign(tTooltip.pData, tTooltip.nSize);
        }
        pWrapper->m_onClickMessage.Take(MessageData("KeyBindingPanelMessage", "StartBinding", StartBinding(nAction, nRow, true)));
    }
}
