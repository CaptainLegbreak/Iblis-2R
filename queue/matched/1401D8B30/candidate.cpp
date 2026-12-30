#include <string.h>
struct Point
{
    int x;
    int y;
};
struct Data_1401D8B30
{
    char p00[0xC];
    int nVersion;                               // 0x0C
    char p10[0x10];
    void* pFirst;                               // 0x20
    void* pSecond;                              // 0x28
};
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
    char _unk0x38[0x10];
    float fAnchorX;                                    // +0x48
    float fAnchorY;                                    // +0x4C
    char _unk0x50[0x02];
    bool bFitToParent;                                 // +0x52
    char _unk0x53[0x1D];
    D2UIRectStrc tRect;                                // +0x70
    float fScale;                                      // +0x80

    D2UIRectStrc GetRect() const;
    D2UIPointStrc sub_0000000140154A90() const;
};

// The verified rectangle getter, kept in this unit so the compiler knows which registers it leaves alone, as LTCG
// did: a bFitToParent widget has its parent's size at the origin, any other one its own position and size.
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
}


struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Click(Point tPoint);       // +0x98

    const char* name;                       // 0x08
    char pad10[0x50 - 0x10];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                       // 0x52
    char pad53[5];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
    char pad68[8];
    D2UIRectStrc tRect;                     // 0x70
};
struct Button : Widget
{
    char pad080[0x544 - 0x80];
    Point tHotspot;                         // 0x544
};
struct ListView : Widget
{
    char pad080[0xD8 - 0x80];
    Widget* m_content;                      // 0xD8
};
struct DialogPanel : Widget
{
    char pad080[0x178 - 0x80];
    void* p178;                             // 0x178
    char pad180[0x234 - 0x180];
    int m_version;                          // 0x234
    char pad238[1];
    bool m_showBorder;                      // 0x239
    char pad23A[6];
    Widget* m_templates;                    // 0x240
    ListView* m_list;                       // 0x248
    Widget* m_previous;                     // 0x250

    void ShowBorder(bool bShow);
    void Fill(Data_1401D8B30* pData);
};
struct SelectionGroup
{
    char pad000[0x188];
    Widget* pSelected;                      // 0x188
};
struct UI
{
    char pad000[0xD0];
    SelectionGroup* group;                  // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

Widget* sub_00000001405F7C10(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the same object under the type this unit uses
void sub_00000001401D8FB0(DialogPanel* pPanel, Data_1401D8B30* pData);   // 0x00000001401D8FB0
void sub_00000001405F7710(Widget* pParent, Widget* pChild);   // 0x00000001405F7710
// iblis: differs the same object under the type this unit uses
void sub_00000001405ED370(void* p, bool b);   // 0x00000001405ED370
void sub_0000000140610570(ListView* pView, bool bKeep);   // 0x0000000140610570
// iblis: differs the same object under the type this unit uses
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
WidgetType* sub_00000001406034D0();   // 0x00000001406034D0
struct Object_1405F8A90;
struct OwnedVector_1405F89D0;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0

struct IAllocator_1405E7EA0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, int nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
inline IAllocator_1405E7EA0* Heap() { return reinterpret_cast<IAllocator_1405E7EA0*>((char*)&g_0000000141998D18); }

extern const char g_00000001416515F0[];   // 0x00000001416515F0
void sub_000000014005CDB0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDB0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

struct Object_1405F75A0
{
    const void* pVtbl;                      // 0x00
    char aName[0x28];                       // 0x08
    void* pOwner;                           // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* p58;                              // 0x58
    void* p60;                              // 0x60
    void* p68;                              // 0x68
    void* p70;                              // 0x70
    void* p78;                              // 0x78
    float f80;                              // 0x80
};

inline unsigned long long Length_1405F75A0(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

// Constructor: sets the vtable, copies the name, stores the owner and clears the rest.
__forceinline Object_1405F75A0* Construct_1405F75A0(Object_1405F75A0* pThis, const char* szName, void* pOwner)
{
    pThis->pVtbl = g_00000001416515F0;
    void* pName = pThis->aName;
    unsigned long long nLength = Length_1405F75A0(szName);
    sub_000000014005CDB0(pName, szName, nLength);
    pThis->pOwner = pOwner;
    pThis->p38 = 0;
    pThis->p40 = 0;
    pThis->p48 = 0;
    pThis->b50 = true;
    pThis->b51 = true;
    pThis->b52 = false;
    pThis->p58 = 0;
    pThis->p60 = 0;
    pThis->p68 = 0;
    pThis->p70 = 0;
    pThis->p78 = 0;
    pThis->f80 = 1.0f;
    return pThis;
}

unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Event_140C6BD90
{
    unsigned long long manager;             // 0x00
    unsigned long long event;               // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18

    __forceinline Event_140C6BD90(unsigned long long nEvent, unsigned long long nManager) { data = nullptr; flag = true; manager = nManager; event = nEvent; }
    __forceinline Event_140C6BD90(const char* szEvent, const char* szManager, const char* szText, unsigned long long nSize);
};
struct Manager_140C6BD90
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Event_140C6BD90* pEvent);
};
// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140C6BD90(const char* name)
{
    return sub_000000014005FAB0(name + 1, (0xcbf29ce484222325ull ^ (unsigned char)*name) * 0x100000001b3ull);
}
__forceinline Event_140C6BD90::Event_140C6BD90(const char* szEvent, const char* szManager, const char* szText, unsigned long long nSize)
{
    unsigned long long nEvent = HashName_140C6BD90(szEvent);
    unsigned long long nManager = HashName_140C6BD90(szManager);
    data = nullptr;
    flag = true;
    manager = nManager;
    event = nEvent;
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), szText, nSize);
    flag = true;
}
__forceinline void Release(Event_140C6BD90* pMessage) { if (pMessage->data) Heap()->Free(pMessage->data); }
__forceinline void Send(Event_140C6BD90* pMessage)
{
    Manager_140C6BD90* pReceiver = reinterpret_cast<Manager_140C6BD90*>(g_0000000141E076A8);
    if (pReceiver)
        pReceiver->Send(pMessage);
}
__forceinline void SetText(Event_140C6BD90* pMessage, const char* szText, unsigned long long nSize)
{
    sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(pMessage), szText, nSize);
    pMessage->flag = true;
}
__forceinline void SendRef(const Event_140C6BD90& tMessage) { Send(const_cast<Event_140C6BD90*>(&tMessage)); }
typedef void (*Method)(Widget*, bool);
struct Vtbl { void* p[9]; Method SetVisible; Method SetEnabled; };
struct Raw { Vtbl* pVtbl; };
inline void CallVt(Widget* pWidget, Method Vtbl::*pm, bool b) { Method pfn = ((Raw*)pWidget)->pVtbl->*pm; pfn(pWidget, b); }
inline void CallSlot(Widget* pWidget, int nSlot, bool bValue)
{
    typedef void (*Method)(Widget*, bool);
    Method pfn = (*(Method**)pWidget)[nSlot];
    pfn(pWidget, bValue);
}
inline void DialogPanel::ShowBorder(bool bShow)
{
    Widget* pCatcher = sub_00000001405F7C10(this, "ClickCatcher");
    if (pCatcher)
    {
        pCatcher->SetVisible(bShow);
        pCatcher->SetEnabled(bShow);
    }
    Widget* pBorder = sub_00000001405F7C10(this, "DialogBorder");
    if (pBorder)
    {
        { Method pfn = ((Raw*)pBorder)->pVtbl->SetVisible; bool b = false; if (bShow && m_showBorder) b = true; pfn(pBorder, b); }
        { Method pfn = ((Raw*)pBorder)->pVtbl->SetEnabled; bool b = false; if (bShow && m_showBorder) b = true; pfn(pBorder, b); }
    }
}
inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    auto value1 = (unsigned char)*szRight++;
    int nRight = value1;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        auto value2 = *szLeft++;
        nLeft = (unsigned char)value2;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
struct WidgetVector
{
    Widget** pData;
    unsigned long long nCount;
};
inline bool RemoveFrom(Widget*** pBegin, const char* szName)
{
    WidgetVector* pVector = (WidgetVector*)pBegin;
    for (Widget** ppChild = pVector->pData, **ppEnd = pVector->pData + pVector->nCount; ppChild != ppEnd; ++ppChild)
    {
        if (IsSameName((*ppChild)->name, szName))
        {
            sub_00000001405F89D0((OwnedVector_1405F89D0*)pVector, (Object_1405F8A90**)ppChild);
            return true;
        }
    }
    return false;
}
inline D2UIRectStrc GetRectOf(const Widget* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = ((const D2UIWidgetStrc*)pWidget)->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);

    }
    return pWidget->tRect;
}
inline D2UIPointStrc GetSize(const Widget* pWidget) { D2UIRectStrc tRect = GetRectOf(pWidget); return tRect.tSize; }

inline void SetSize(Widget* pWidget, D2UIPointStrc tSize) { pWidget->tRect.tSize.nX = tSize.nX; pWidget->tRect.tSize.nY = tSize.nY; }

inline Widget* GetChild(const Widget* pWidget, int n)
{
    if (n >= 0 && (unsigned int)n < pWidget->count)
        return pWidget->begin[n];
    return nullptr;
}
template <typename Type, Type* (*pfnType)()>
inline Widget* Cast(Widget* pChild)
{
    if (pChild)
    {
        WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}
inline void ClickButton(Button* pButton) { pButton->Click(pButton->tHotspot); }
inline int GetCount(ListView* pList) { return (int)pList->m_content->count; }
inline Button* GetEntry(ListView* pList, int n) { return (Button*)GetChild(pList->m_content, n); }
inline Widget* FindPanel(const char* szName) { return g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : nullptr; }

// Builds the dialog from its data: a fresh list of entries, the border and the catcher, then selects the first entry; the reconnect panel goes back on top.
// 0x00000001401D8B30
void DialogPanel::Fill(Data_1401D8B30* pData)
{
    m_list = nullptr;
    RemoveFrom(&begin, "ActiveElements");
    void* pMemory = Heap()->Alloc(sizeof(Object_1405F75A0), 4);
    Widget* pElements = pMemory ? (Widget*)Construct_1405F75A0((Object_1405F75A0*)pMemory, "ActiveElements", this) : nullptr;
    sub_00000001405F7710(this, pElements);
    m_showBorder = true;
    sub_00000001401D8FB0(this, pData);
    ShowBorder(true);
    Widget* pCatcher = sub_00000001405F7C10(this, "ClickCatcher");
    SetSize(pCatcher, GetSize(this));
    p178 = pData->pFirst ? pData->pFirst : pData->pSecond;
    m_version = pData->nVersion;
    Widget* pSelected = g_0000000141E076A8->group->pSelected;
    if (pSelected && pSelected != this && pSelected->visible)
        m_previous = pSelected;
    if (m_showBorder)
    {
        if (m_list && GetCount(m_list) > 0)
            ClickButton(GetEntry(m_list, 0));
    }
    else
    {
        Button* pButton = (Button*)Cast<WidgetType, sub_00000001406034D0>(GetChild(pElements, 0));
        if (pButton)
            ClickButton(pButton);
    }
    sub_00000001405ED370(g_0000000141E076A8->group, true);
    if (m_list)
        sub_0000000140610570(m_list, false);
    Widget* pReconnect = FindPanel("ControllerReconnectPanel");
    if (pReconnect && pReconnect->active && pReconnect->visible)
    {
        Event_140C6BD90 tClosePanel("ClosePanel", "PanelManager", "ControllerReconnectPanel", 0x19);
        Send(&tClosePanel);
        Release(&tClosePanel);
        Event_140C6BD90 tOpenPanel("OpenPanel", "PanelManager", "ControllerReconnectPanel", 0x19);
        Send(&tOpenPanel);
        Release(&tOpenPanel);
    }
}
