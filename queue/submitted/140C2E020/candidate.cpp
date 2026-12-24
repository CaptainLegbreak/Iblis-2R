// Shows or hides the chronicle's rewards: the parts it moves slide by the panel's width, and so does the open page.
#include <string.h>
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
inline unsigned long long HashName(const char* szName)
{
    return sub_000000014005FAB0(szName, 0xCBF29CE484222325ull);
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
    __forceinline String_1400357E0(const char* szText);
    __forceinline String_1400357E0(const char* pText, unsigned long long nLength);
    __forceinline String_1400357E0(const String_1400357E0& tOther);
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
void* sub_0000000140084AD0(void* pThis, const char* szFormat, ...);   // 0x0000000140084AD0
__forceinline String_1400357E0::String_1400357E0(const char* szText)
{
    sub_000000014005CDB0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
__forceinline String_1400357E0::String_1400357E0(const String_1400357E0& tOther)
{
    sub_000000014005CDB0(this, tOther.pData, tOther.nSize);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_0000000140477D70(&tKey);
}
struct IAllocator_0000000141527E90
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct Message_140C2E020
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    void* pData;                            // 0x10
    bool bOwned;                            // 0x18

    Message_140C2E020(unsigned long long nNewTarget, unsigned long long nNewEvent) : pData(nullptr), bOwned(true)
    {
        nTarget = nNewTarget;
        nEvent = nNewEvent;
    }
    ~Message_140C2E020()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
    void SetText(const char* szText)
    {
        if (szText)
        {
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), szText, strlen(szText) + 1);
            bOwned = true;
        }
    }
};
struct UI
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Send(Message_140C2E020* pMessage);

    char pad08[0xB8 - 0x8];
    bool pending;                           // 0xB8
    bool bText;                             // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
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
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual void Slot8();
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    char pad8[0x30 - 0x8];
    Widget* pParent;                        // 0x30
    char pad38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    bool bFitToParent;                      // 0x52
    char pad53[5];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
EnumType_0000000140122310* sub_0000000140C41730();   // 0x0000000140C41730
struct StringView_0000000140B87920;
String_1400357E0* sub_0000000140B87920(String_1400357E0* pString, const StringView_0000000140B87920* pView);   // 0x0000000140B87920
struct Owner_140C42550;
void sub_0000000140C426E0(Owner_140C42550* pOwner);   // 0x0000000140C426E0
// The recorded bodies of the two widget helpers, so that the compiler knows which registers they leave alone.
namespace callee_1405F7CC0
{
struct Widget {
    void* virtualTable;
    const char* name;
    unsigned char reserved[72];
    Widget** begin;
    unsigned long long count;
};

static __declspec(noinline) Widget* UI_FindDescendantByName(Widget* root, const char* name)
{
    Widget** end = root->begin + root->count;
    for (Widget** it = root->begin; it != end; ++it) {
        Widget* child = *it;
        const char* left = child->name;
        const char* right = name;
        unsigned int a = static_cast<unsigned char>(*left++);
        unsigned int b = static_cast<unsigned char>(*right++);
        while (a) {
            if (a != b)
                goto searchChildren;
            a = static_cast<unsigned char>(*left++);
            b = static_cast<unsigned char>(*right++);
        }
        if (a == b)
            return child;
    searchChildren:
        Widget* match = UI_FindDescendantByName(child, name);
        if (match)
            return match;
    }
    return nullptr;
}
}
namespace callee_1405F8000
{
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

    D2UIRectStrc GetRect() const;
};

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
}
using callee_1405F8000::D2UIPointStrc;
using callee_1405F8000::D2UIRectStrc;
using callee_1405F8000::D2UIWidgetStrc;
inline D2UIRectStrc GetRect_140C2E020(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
    {
        const D2UIRectStrc tParentRect = pWidget->pParent->GetRect();
        return D2UIRectStrc(0, 0, tParentRect.tSize.nX, tParentRect.tSize.nY);
    }
    return pWidget->tRect;
}
struct Text50_140C2E020
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[50];                       // 0x18

    __forceinline Text50_140C2E020()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x8000000000000031ull;
        aBuffer[0] = 0;
        reserve(0);
        pData[0] = 0;
        nSize = 0;
    }
    __forceinline Text50_140C2E020(const Text50_140C2E020& tOther)
    {
        sub_0000000140B87920(reinterpret_cast<String_1400357E0*>(this), reinterpret_cast<const StringView_0000000140B87920*>(&tOther));
    }
    __forceinline ~Text50_140C2E020()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};
struct Part_140C2E020
{
    const char* szName;                     // 0x00
    unsigned long long nLength;             // 0x08
    char pad10[0x18];
};
struct Panel_140C2E020 : Widget
{
    char pad68[0x1A0 - 0x68];
    int nPage;                              // 0x1A0
    char pad1AC[4];
    int nShift;                             // 0x1A8
    char pad1B4[4];
    Part_140C2E020 aParts[10];                      // 0x1B0
    char pad348[0x360 - 0x340];
    Text50_140C2E020 tFirst;                      // 0x360
    Text50_140C2E020 tThird;                      // 0x3B0
    Text50_140C2E020 tSecond;                     // 0x400
};
inline Text50_140C2E020 GetPageName_140C2E020(const Panel_140C2E020* pPanel)
{
    switch (pPanel->nPage)
    {
    case 0: return pPanel->tFirst;
    case 1: return pPanel->tSecond;
    case 2: return pPanel->tThird;
    }
    return Text50_140C2E020();
}
// Finds the named panel when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindPanel_140C2E020(const char* szName)
{
    if (UI* pUI = g_0000000141E076A8)
    {
        if (Widget* pPanel = sub_0000000140620140(pUI, szName))
        {
            WidgetType* pWanted = reinterpret_cast<WidgetType*>(pfnType());
            for (WidgetType* pType = pPanel->GetType(); pType; pType = pType->parent)
            {
                if (pType == pWanted)
                    return pPanel;
            }
        }
    }
    return nullptr;
}
// GetRect where only the position is wanted: a widget that fits its parent is at the origin.
inline D2UIRectStrc GetPlace_140C2E020(const D2UIWidgetStrc* pWidget)
{
    if (pWidget->bFitToParent)
        return D2UIRectStrc(0, 0, 0, 0);
    return pWidget->tRect;
}
inline void Move_140C2E020(D2UIWidgetStrc* pWidget, int nShift)
{
    auto tRect = GetRect_140C2E020(pWidget);
const D2UIPointStrc tPosition = tRect.tPosition;
    const D2UIPointStrc tNew(tPosition.nX + nShift, tPosition.nY);
    pWidget->tRect.tPosition.nX = tNew.nX;
    pWidget->tRect.tPosition.nY = tNew.nY;
}
inline void MovePage_140C2E020(D2UIWidgetStrc* pWidget, int nShift)
{
    const D2UIRectStrc tRect = GetPlace_140C2E020(pWidget);
    const D2UIPointStrc tNew(tRect.tPosition.nX + nShift, tRect.tPosition.nY);
    pWidget->tRect.tPosition.nX = tNew.nX;
    pWidget->tRect.tPosition.nY = tNew.nY;
}
// 0x0000000140C2E020
void sub_0000000140C2E020(Panel_140C2E020* pPanel)
{
    {
        const unsigned long long nEvent = HashName("TogglePanel");
        Message_140C2E020 tMessage(HashName("PanelManager"), nEvent);
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&tMessage), "ChronicleRewardsPanel", 0x16);
        tMessage.bOwned = true;
        if (g_0000000141E076A8)
            g_0000000141E076A8->Send(&tMessage);
    }
    if (g_0000000141DCF25F)
        return;
    UI* pUI = g_0000000141E076A8;
    Widget* pRewards = pUI ? sub_0000000140620140(pUI, "ChronicleRewardsPanel") : nullptr;
    const int nShift = pRewards && pRewards->active ? pPanel->nShift : -pPanel->nShift;
    for (Part_140C2E020& tPart : pPanel->aParts)
    {
        if (!tPart.nLength)
            continue;
        if (Widget* pPart = reinterpret_cast<Widget*>(callee_1405F7CC0::UI_FindDescendantByName(reinterpret_cast<callee_1405F7CC0::Widget*>(pPanel), tPart.szName)))
            Move_140C2E020(reinterpret_cast<D2UIWidgetStrc*>(pPart), nShift);
    }
    Widget* pPage = FindPanel_140C2E020<EnumType_0000000140122310, sub_0000000140C41730>(GetPageName_140C2E020(pPanel).pData);
    if (pPage)
    {
        MovePage_140C2E020(reinterpret_cast<D2UIWidgetStrc*>(pPage), nShift);
        sub_0000000140C426E0(reinterpret_cast<Owner_140C42550*>(pPage));
    }
}
