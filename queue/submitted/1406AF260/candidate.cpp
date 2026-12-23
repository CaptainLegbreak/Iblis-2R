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
void* sub_000000014005EDE0(void* pThis, const char* szFormat, ...);   // 0x000000014005EDE0
__forceinline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}
__forceinline String_140035890::String_140035890(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDA0(this, pText, nLength);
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
struct IAllocator_00000001415B6610
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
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
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the root and the found child are widgets here
struct Widget_1406803A0;
Widget_1406803A0* sub_00000001406803A0(Widget_1406803A0* pOwner);   // 0x00000001406803A0
struct Context_140667470;
struct Node_140667470;
void sub_0000000140667050(Context_140667470* pContext, Node_140667470* pClone);   // 0x0000000140667050
struct OwnedVector_140668310;
struct Object_1406683D0;
Object_1406683D0** sub_0000000140668310(OwnedVector_140668310* pVector, Object_1406683D0** ppWhere);   // 0x0000000140668310
struct Owner_6B2930;
void sub_00000001406B2930(Owner_6B2930* owner);   // 0x00000001406B2930
extern Point g_0000000141EDADD0;   // 0x0000000141EDADD0
// iblis: differs the mouse position is copied whole here
extern const char g_000000014173E278[];   // 0x000000014173E278
// A plain widget as its constructor leaves it.
struct NewWidget_1406AF260
{
    const void* pVtbl;                      // 0x00
    String_140035890 tName;                 // 0x08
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

    __forceinline NewWidget_1406AF260(const char* pName, unsigned long long nName, Widget* pParent_)
        : pVtbl(g_000000014173E278), tName(pName, nName), pParent(pParent_), p38(nullptr), p40(nullptr), p48(nullptr), b50(true), b51(true),
          b52(false), pChildren(nullptr), nChildren(0), nCapacity(0), x(0), y(0), w(0), h(0), fScale(1.0f)
    {
    }
};
inline void* operator new(unsigned long long, void* p) noexcept
{
    return p;
}
struct Bar_1406AF260 : Widget
{
    char pad88[0x5D0 - 0x88];
    bool b5D0;                              // 0x5D0
};
struct List_1406AF260 : Widget
{
    char pad88[0xC0 - 0x88];
    Bar_1406AF260* pScroll;                         // 0xC0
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
void sub_00000001406AF4E0(List_1406AF260* pList);   // 0x00000001406AF4E0

inline void AddChild_1406AF260(Widget* pParent, Widget* pChild)
{
    sub_0000000140667050(reinterpret_cast<Context_140667470*>(pParent), reinterpret_cast<Node_140667470*>(pChild));
}
// Hangs a child of one widget on another.
inline void MoveChild_1406AF260(Widget* pFrom, Widget* pChild, Widget* pTo)
{
    if (pFrom == pTo)
        return;
    for (Widget** pp = pFrom->begin; pp != pFrom->begin + pFrom->count; ++pp)
    {
        if (*pp == pChild)
        {
            *pp = nullptr;
            sub_0000000140668310(reinterpret_cast<OwnedVector_140668310*>(&pFrom->begin), reinterpret_cast<Object_1406683D0**>(pp));
            pChild->pParent = pTo;
            if (pTo)
                AddChild_1406AF260(pTo, pChild);
            return;
        }
    }
}

// 0x00000001406AF260
void sub_00000001406AF260(List_1406AF260* pList)
{
    pList->pTemplate = reinterpret_cast<Widget*>(sub_00000001406803A0(reinterpret_cast<Widget_1406803A0*>(pList)));
    pList->pTemplate->SetVisible(false);
    pList->pTemplate->SetEnabled(false);
    void* pMemory = (&g_0000000141A87F18)->Allocate(0x88, 4);
    pList->pContainer = reinterpret_cast<Widget*>(pMemory ? new (pMemory) NewWidget_1406AF260("Container", 9, pList) : nullptr);
    pList->pContainer->OnAttach();
    AddChild_1406AF260(pList, pList->pContainer);
    if (pList->fSpeed < 1.0f)
        pList->fSpeed = 1.0f;
    sub_00000001406AF4E0(pList);
    sub_00000001406B2930(reinterpret_cast<Owner_6B2930*>(pList));
    pList->bHasEmpty = pList->nEmptyName != 0;
    if (pList->nEmptyName)
    {
        pList->pEmpty = UI_FindDescendantByName(pList, pList->pEmptyName);
        if (pList->pEmpty)
        {
            MoveChild_1406AF260(pList, pList->pEmpty, pList->pContainer);
            pList->pEmpty->SetVisible(false);
            pList->pEmpty->SetEnabled(false);
        }
    }
    else if (pList->pScroll)
        pList->pScroll->b5D0 = true;
    if (pList->bAtMouse)
        pList->tPlace = g_0000000141EDADD0;
}
