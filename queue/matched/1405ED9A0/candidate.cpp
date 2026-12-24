// Moves the group's selection: to the widget with the given name, or, while that one isn't shown, to the neighbour it names
// in the asked direction, and so on; else one step in that direction, or to the group's first widget.
#include <string.h>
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
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Cell_1405ED9A0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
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
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool CanSelect(Cell_1405ED9A0 tCell);   // +0x88
    virtual void Slot18();
    virtual void Select(Cell_1405ED9A0 tCell);      // +0x98

    char pad8[0x30 - 8];
    Widget* pParent;                        // 0x30
    char pad38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
struct EnumType_0000000140122310;
EnumType_0000000140122310* sub_00000001406034D0();   // 0x00000001406034D0
struct Node_1405EC450;
bool sub_00000001405EC450(Node_1405EC450* pNode);   // 0x00000001405EC450
struct Neighbour_1405ED9A0
{
    String_1400357E0 tName;                 // 0x00
    char pad28[8];
};
struct Selectable_1405ED9A0 : Widget
{
    char pad68[0x160 - 0x68];
    struct Widget_1405FEBE0* handle;        // 0x160
    char pad168[0x338 - 0x168];
    Neighbour_1405ED9A0 aNeighbours[4];             // 0x338
    char pad3F8[0x544 - 0x3F8];
    Cell_1405ED9A0 tCell;                           // 0x544

    const Neighbour_1405ED9A0* GetNeighbour(int nDirection) const
    {
        const Neighbour_1405ED9A0* pNeighbour = aNeighbours;
        switch (nDirection)
        {
        case 0:
            break;
        case 1:
            pNeighbour += 1;
            break;
        case 2:
            pNeighbour += 2;
            break;
        case 3:
            pNeighbour += 3;
            break;
        default:
            pNeighbour = nullptr;
            break;
        }
        return pNeighbour;
    }
    String_1400357E0 GetNeighbourName(int nDirection) const { return GetNeighbour(nDirection)->tName; }
    bool IsShown() const { return visible && (!pParent || sub_00000001405EC450(reinterpret_cast<Node_1405EC450*>(pParent))); }
};
struct Request_1405ED9A0
{
    String_1400357E0 tName;                 // 0x00
    bool bDirection;                        // 0x28
    int nDirection;                         // 0x2C
};
struct Controller_1405ED9A0
{
    char pad000[0x180];
    char tRegistry[8];                      // 0x180
    Selectable_1405ED9A0* pRoot;                    // 0x188
    void* p190;                             // 0x190
    Widget* pActive;                        // 0x198
};
struct Controller_1405ED7E0;
void sub_00000001405ED7E0(Controller_1405ED7E0* pThis, int nButton);   // 0x00000001405ED7E0
struct Screen_1405FEBE0;
struct Widget_1405FEBE0;
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis);   // 0x00000001405FEBE0
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0
struct Setting_0000000140093760;
Setting_0000000140093760* sub_0000000140142650();   // 0x0000000140142650
struct sub_00000001407B2D20_Pipe;
int sub_00000001407B2D20(sub_00000001407B2D20_Pipe* pPipe);   // 0x00000001407B2D20
// iblis: differs it hands on the value its second step gives, which this caller uses
int sub_000000014009AA70(const char* szName);   // 0x000000014009AA70
void sub_00000001400F0180(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern unsigned char g_0000000141DEBB2D;   // 0x0000000141DEBB2D
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_1405ED9A0(Widget* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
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

inline Selectable_1405ED9A0* FindSelectable_1405ED9A0(Widget* pRoot, const char* szName)
{
    return static_cast<Selectable_1405ED9A0*>(FindTyped_1405ED9A0<EnumType_0000000140122310, sub_00000001406034D0>(pRoot, szName));
}

// 0x00000001405ED9A0
void sub_00000001405ED9A0(Controller_1405ED9A0* pThis, const Request_1405ED9A0* pRequest)
{
    if (pRequest->tName.nSize > 0)
    {
        Selectable_1405ED9A0* pWidget = FindSelectable_1405ED9A0(pThis->pRoot, pRequest->tName.pData);
        while (pWidget && !pWidget->IsShown())
            pWidget = FindSelectable_1405ED9A0(pThis->pRoot, pWidget->GetNeighbourName(pRequest->nDirection).pData);
        if (pWidget && pWidget->IsShown() && pWidget->CanSelect(pWidget->tCell))
        {
            pWidget->Select(pWidget->tCell);
            if (g_0000000141DCF25F && !g_0000000141DEBB2D && sub_00000001407B2D20(reinterpret_cast<sub_00000001407B2D20_Pipe*>(sub_0000000140142650())))
            {
                if (const int nSound = sub_000000014009AA70("cursor_movement_hd"))
                    sub_00000001400F0180(nSound, nullptr, nullptr, nullptr, false);
            }
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
    }
    if (pRequest->bDirection)
        sub_00000001405ED7E0(reinterpret_cast<Controller_1405ED7E0*>(pThis), pRequest->nDirection);
    else
    {
        Selectable_1405ED9A0* pRoot = pThis->pRoot;
        if (!pRoot || pThis->p190)
            return;
        Widget_1405FEBE0* pHandle = pRoot->handle;
        if (!pHandle)
            pHandle = sub_00000001405FEBE0(reinterpret_cast<Screen_1405FEBE0*>(pRoot));
        pRoot->handle = pHandle;
        sub_00000001405EDCB0(reinterpret_cast<Registry*>(pThis->tRegistry), reinterpret_cast<SelectionWidget_1405EDCB0*>(pRoot), reinterpret_cast<SelectionWidget_1405EDCB0*>(pHandle));
        pThis->pActive = pRoot;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
}
