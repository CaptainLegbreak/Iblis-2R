// iblis: std:c++17
#include <string.h>
// A list is built: makes its template and its container, takes its scroll bar and places itself where the mouse is.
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
struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Point
{
    int x;
    int y;
};
struct Widget
{
    virtual void Slot0();
    virtual void OnAttach();                // +0x08
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void OnActivate();              // slot 6
    virtual void OnDeactivate();            // slot 7
    virtual bool Contains(Point tPoint);    // +0x40
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58

    const char* name;                       // 0x08
    char pad10[0x30 - 0x10];
    Widget* pParent;                        // 0x30
    char pad38[0x50 - 0x38];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** begin;                         // 0x58
    unsigned long long count;               // 0x60
    char pad68[0x88 - 0x68];
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
// iblis: differs the root and the found child are widgets here
struct Widget_140610A00;
Widget_140610A00* sub_0000000140610A00(Widget_140610A00* pOwner);   // 0x0000000140610A00
struct Context_1405F7B30;
struct Node_1405F7B30;
void sub_00000001405F7710(Context_1405F7B30* pContext, Node_1405F7B30* pClone);   // 0x00000001405F7710
struct OwnedVector_1405F89D0;
struct Object_1405F8A90;
Object_1405F8A90** sub_00000001405F89D0(OwnedVector_1405F89D0* pVector, Object_1405F8A90** ppWhere);   // 0x00000001405F89D0
struct Owner_6B2930;
void sub_0000000140643140(Owner_6B2930* owner);   // 0x0000000140643140
extern Point g_0000000141DEBB30;   // 0x0000000141DEBB30
// iblis: differs the mouse position is copied whole here
extern const char g_00000001416515F0[];   // 0x00000001416515F0
// A plain widget as its constructor leaves it.
struct NewWidget_14063FA60
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tName;                 // 0x08
    Widget* pParent;                        // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40
    void* p48;                              // 0x48
    bool b50;                               // 0x50
    bool b51;                               // 0x51
    bool b52;                               // 0x52
    void* pChildren;                        // 0x58
    unsigned long long nChildren;           // 0x60
    unsigned long long nCapacity;           // 0x68
    int x;                                  // 0x70
    int y;                                  // 0x74
    int w;                                  // 0x78
    int h;                                  // 0x7C
    float fScale;                           // 0x80

    __forceinline NewWidget_14063FA60(const char* pName, unsigned long long nName, Widget* pParent_)
        : pVtbl(g_00000001416515F0), tName(pName, nName), pParent(pParent_), p38(nullptr), p40(nullptr), p48(nullptr), b50(true), b51(true),
          b52(false), pChildren(nullptr), nChildren(0), nCapacity(0), x(0), y(0), w(0), h(0), fScale(1.0f)
    {
    }
};
inline void* operator new(unsigned long long, void* p) noexcept
{
    return p;
}
struct Bar_14063FA60 : Widget
{
    char pad88[0x5D0 - 0x88];
    bool b5D0;                              // 0x5D0
};
struct List_14063FA60 : Widget
{
    char pad88[0xC0 - 0x88];
    Bar_14063FA60* pScroll;                         // 0xC0
    char padC8[0xD0 - 0xC8];
    Widget* pTemplate;                      // 0xD0
    Widget* pContainer;                     // 0xD8
    char padE0[0xE4 - 0xE0];
    bool bHasEmpty;                         // 0xE4
    Widget* pEmpty;                         // 0xE8
    const char* pEmptyName;                 // 0xF0
    unsigned long long nEmptyName;          // 0xF8
    char pad100[0x16A - 0x100];
    bool bAtMouse;                          // 0x16A
    Point tPlace;                           // 0x16C
    float fSpeed;                           // 0x174
};
void sub_000000014063FCE0(List_14063FA60* pList);   // 0x000000014063FCE0

inline void AddChild_14063FA60(Widget* pParent, Widget* pChild)
{
    sub_00000001405F7710(reinterpret_cast<Context_1405F7B30*>(pParent), reinterpret_cast<Node_1405F7B30*>(pChild));
}
// Hangs a child of one widget on another.
inline void MoveChild_14063FA60(Widget* pFrom, Widget* pChild, Widget* pTo)
{
    if (pFrom == pTo)
        return;
    for (Widget** pp = pFrom->begin; pp != pFrom->begin + pFrom->count; ++pp)
    {
        if (*pp == pChild)
        {
            *pp = nullptr;
            sub_00000001405F89D0(reinterpret_cast<OwnedVector_1405F89D0*>(&pFrom->begin), reinterpret_cast<Object_1405F8A90**>(pp));
            pChild->pParent = pTo;
            if (pTo)
                AddChild_14063FA60(pTo, pChild);
            return;
        }
    }
}

// 0x000000014063FA60
void sub_000000014063FA60(List_14063FA60* pList)
{
    pList->pTemplate = reinterpret_cast<Widget*>(sub_0000000140610A00(reinterpret_cast<Widget_140610A00*>(pList)));
    pList->pTemplate->SetVisible(false);
    pList->pTemplate->SetEnabled(false);
    void* pMemory = (&g_0000000141998D18)->Allocate(0x88, 4);
    pList->pContainer = reinterpret_cast<Widget*>(pMemory ? new (pMemory) NewWidget_14063FA60("Container", 9, pList) : nullptr);
    pList->pContainer->OnAttach();
    AddChild_14063FA60(pList, pList->pContainer);
    if (pList->fSpeed < 1.0f)
        pList->fSpeed = 1.0f;
    sub_000000014063FCE0(pList);
    sub_0000000140643140(reinterpret_cast<Owner_6B2930*>(pList));
    pList->bHasEmpty = pList->nEmptyName != 0;
    if (pList->nEmptyName)
    {
        pList->pEmpty = UI_FindDescendantByName(pList, pList->pEmptyName);
        if (pList->pEmpty)
        {
            MoveChild_14063FA60(pList, pList->pEmpty, pList->pContainer);
            pList->pEmpty->SetVisible(false);
            pList->pEmpty->SetEnabled(false);
        }
    }
    else if (pList->pScroll)
        pList->pScroll->b5D0 = true;
    if (pList->bAtMouse)
        pList->tPlace = g_0000000141DEBB30;
}
