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
    __forceinline String_140035890(const char* szText);
    __forceinline String_140035890(const char* pText, unsigned long long nLength);
    __forceinline String_140035890(const String_140035890& tOther);
    __forceinline ~String_140035890()
    {
        if (!bNotOwned)
        {
            char* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890& append(const char* pText, unsigned long long nLength);   // 0x000000014005F130
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
}
__forceinline String_140035890::String_140035890(const String_140035890& tOther)
{
    sub_000000014005CDA0(this, tOther.pData, tOther.nSize);
}
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_00000001404C3C50(const StringView* pName);   // 0x00000001404C3C50
// iblis: differs the same object under the type this unit uses
inline const char* Localize(const StringView& tKey)
{
    return sub_00000001404C3C50(&tKey);
}
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Cell_14065D360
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
    virtual bool CanSelect(Cell_14065D360 tCell);   // +0x88
    virtual void Slot18();
    virtual void Select(Cell_14065D360 tCell);      // +0x98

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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
struct EnumType_000000014014D5A0;
EnumType_000000014014D5A0* sub_0000000140672D80();   // 0x0000000140672D80
struct Node_14065BDA0;
bool sub_000000014065BDA0(Node_14065BDA0* pNode);   // 0x000000014065BDA0
struct Neighbour_14065D360
{
    String_140035890 tName;                 // 0x00
    char pad28[8];
};
struct Selectable_14065D360 : Widget
{
    char pad68[0x160 - 0x68];
    struct Widget_14066E520* handle;        // 0x160
    char pad168[0x338 - 0x168];
    Neighbour_14065D360 aNeighbours[4];             // 0x338
    char pad3F8[0x544 - 0x3F8];
    Cell_14065D360 tCell;                           // 0x544

    const Neighbour_14065D360* GetNeighbour(int nDirection) const
    {
        const Neighbour_14065D360* pNeighbour = aNeighbours;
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
    String_140035890 GetNeighbourName(int nDirection) const { return GetNeighbour(nDirection)->tName; }
    bool IsShown() const { return visible && (!pParent || sub_000000014065BDA0(reinterpret_cast<Node_14065BDA0*>(pParent))); }
};
struct Request_14065D360
{
    String_140035890 tName;                 // 0x00
    bool bDirection;                        // 0x28
    int nDirection;                         // 0x2C
};
struct Controller_14065D360
{
    char pad000[0x180];
    char tRegistry[8];                      // 0x180
    Selectable_14065D360* pRoot;                    // 0x188
    void* p190;                             // 0x190
    Widget* pActive;                        // 0x198
};
struct Controller_14065D1A0;
void sub_000000014065D1A0(Controller_14065D1A0* pThis, int nButton);   // 0x000000014065D1A0
struct Screen_14066E520;
struct Widget_14066E520;
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis);   // 0x000000014066E520
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670
struct Setting_00000001400A4060;
Setting_00000001400A4060* sub_0000000140170DF0();   // 0x0000000140170DF0
struct sub_0000000140823E40_Pipe;
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs it hands on the value its second step gives, which this caller uses
int sub_00000001400AB7F0(const char* szName);   // 0x00000001400AB7F0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern unsigned char g_0000000141EDADCD;   // 0x0000000141EDADCD
struct UI
{
    char pad00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// Finds the named descendant when its type is, or derives from, the wanted one.
template <typename Type, Type* (*pfnType)()>
inline Widget* FindTyped_14065D360(Widget* pPanel, const char* szName)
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

inline Selectable_14065D360* FindSelectable_14065D360(Widget* pRoot, const char* szName)
{
    return static_cast<Selectable_14065D360*>(FindTyped_14065D360<EnumType_000000014014D5A0, sub_0000000140672D80>(pRoot, szName));
}

// 0x000000014065D360
void sub_000000014065D360(Controller_14065D360* pThis, const Request_14065D360* pRequest)
{
    if (pRequest->tName.nSize > 0)
    {
        Selectable_14065D360* pWidget = FindSelectable_14065D360(pThis->pRoot, pRequest->tName.pData);
        while (pWidget && !pWidget->IsShown())
            pWidget = FindSelectable_14065D360(pThis->pRoot, pWidget->GetNeighbourName(pRequest->nDirection).pData);
        if (pWidget && pWidget->IsShown() && pWidget->CanSelect(pWidget->tCell))
        {
            pWidget->Select(pWidget->tCell);
            if (g_0000000141EBE4B7 && !g_0000000141EDADCD && sub_0000000140823E40(reinterpret_cast<sub_0000000140823E40_Pipe*>(sub_0000000140170DF0())))
            {
                if (const int nSound = sub_00000001400AB7F0("cursor_movement_hd"))
                    sub_000000014010F530(nSound, nullptr, nullptr, nullptr, false);
            }
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
    }
    if (pRequest->bDirection)
        sub_000000014065D1A0(reinterpret_cast<Controller_14065D1A0*>(pThis), pRequest->nDirection);
    else
    {
        Selectable_14065D360* pRoot = pThis->pRoot;
        if (!pRoot || pThis->p190)
            return;
        Widget_14066E520* pHandle = pRoot->handle;
        if (!pHandle)
            pHandle = sub_000000014066E520(reinterpret_cast<Screen_14066E520*>(pRoot));
        pRoot->handle = pHandle;
        sub_000000014065D670(reinterpret_cast<Registry*>(pThis->tRegistry), reinterpret_cast<SelectionWidget_14065D670*>(pRoot), reinterpret_cast<SelectionWidget_14065D670*>(pHandle));
        pThis->pActive = pRoot;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}
