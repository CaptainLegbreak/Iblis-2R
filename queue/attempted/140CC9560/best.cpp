#include <cstring>
#include <emmintrin.h>
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
 __declspec(noinline)
 D2UIPointStrc sub_00000001401891A0()const;
};
struct sub_0000000140189160_Node {char unk0x00[0x30];sub_0000000140189160_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140189160(sub_0000000140189160_Node* p); // 0x0000000140189160
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140189160
static float sub_0000000140189160(sub_0000000140189160_Node* p){return (p->pParent?sub_0000000140189160(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_1401891A0(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x00000001401891A0
D2UIPointStrc D2UIWidgetStrc::sub_00000001401891A0()const {auto p=this;float scale=(p->pParent?sub_0000000140189160((sub_0000000140189160_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_1401891A0(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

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
    __forceinline String_140035890(const char* pText);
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
__forceinline String_140035890::String_140035890(const char* pText)
{
    sub_000000014005CDA0(this, pText, *pText ? strlen(pText) : 0);
}
// A message to a panel: the panel's name, the message's name and its data.
struct Message
{
    unsigned long long nPanel;              // 0x00
    unsigned long long nMessage;            // 0x08
    void* pData;                            // 0x10
    bool bDefault;                          // 0x18

    __forceinline Message(const char* szPanel, const char* szMessage, const char* szData, unsigned long long nSize)
    {
        auto nEvent = sub_00000001400649B0(szMessage, 0xCBF29CE484222325ull);
        auto nManager = sub_00000001400649B0(szPanel, 0xCBF29CE484222325ull);
        pData = nullptr;
        bDefault = true;
        nPanel = nManager;
        nMessage = nEvent;
        sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(this), szData, nSize);
        bDefault = true;
    }
    __forceinline ~Message()
    {
        if (pData)
            (&g_0000000141A87F18)->Free(pData);
    }
};
struct Item_1406AE670;
struct Vector_1406AE670
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Vector_1406AE670() : pData(nullptr), nSize(0), nCapacity(0) {}
    void PushBack(Item_1406AE670&& tValue);   // 0x00000001406AE670
};
struct Array_14005CE20
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_14005CE20() : pData(nullptr), nSize(0), nCapacity(0) {}
    void Append(const String_140035890& tValue);   // 0x00000001400B0BF0
};
struct DynArray;
void sub_000000014005CC30(DynArray* pArray);   // 0x000000014005CC30
struct Array_14065AE60;
void sub_000000014065AE60(Array_14065AE60* pThis);   // 0x000000014065AE60
// The lines of a context menu and what each of them sends.
struct ContextMenuItems
{
    struct Names : Array_14005CE20
    {
        __forceinline ~Names() { sub_000000014005CC30(reinterpret_cast<DynArray*>(this)); }
    } tNames;                               // 0x00
    struct Messages : Vector_1406AE670
    {
        __forceinline ~Messages() { sub_000000014065AE60(reinterpret_cast<Array_14065AE60*>(this)); }
    } tMessages;                            // 0x18

    __forceinline void Add(const String_140035890& tName, Message&& tMessage)
    {
        tNames.Append(tName);
        tMessages.PushBack(reinterpret_cast<Item_1406AE670&&>(tMessage));
    }
};
struct Uninitialized
{
    char aBytes[0x28];                      // a string that the function called with it destroys
};
struct Point;
struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
struct Position
{
    int x;                                  // 0x00
    int y;                                  // 0x04
};
struct Extent
{
    int nWidth;                             // 0x00
    int nHeight;                            // 0x04
};
void sub_0000000140656EA0(String_140035890* pTitle, const ContextMenuItems& tItems, Position tPosition, int nAlign);   // 0x0000000140656EA0
struct Widget;
struct LootFilterProfilePanel
{
    char unk0x000[0x180];
    Widget* m_profileOptionsButton;         // 0x180

    void OpenProfileOptions();
};

// Opens the menu with what can be done with a profile next to its button.
// 0x0000000140CC9560
void LootFilterProfilePanel::OpenProfileOptions()
{
    Widget* const pButton = m_profileOptionsButton;
    if (!pButton)
        return;
    Position tMenu;
    Position tPosition = *reinterpret_cast<Position*>(PositionPhysical_140D096B0(reinterpret_cast<Widget_140667CC0*>(pButton), reinterpret_cast<Point*>(&tMenu)));
    Extent tSize = reinterpret_cast<const Extent&>(static_cast<const D2UIPointStrc&>(reinterpret_cast<const D2UIWidgetStrc*>(pButton)->sub_00000001401891A0()));
    const Extent tHalf = { tSize.nWidth, tSize.nHeight / 2 };
    tPosition.x += tHalf.nWidth;
    tPosition.y += tHalf.nHeight;
    tMenu = tPosition;
    ContextMenuItems tItems;
    const String_140035890 tRename(Localize({ "RenameProfile", 13 }));
    tItems.Add(tRename, Message("PanelManager", "OpenPanel", "LootFilterRenameProfileModal", sizeof("LootFilterRenameProfileModal")));
    {
        const String_140035890 tShare(Localize({ "ShareProfile", 12 }));
        tItems.Add(tShare, Message("PanelManager", "OpenPanel", "LootFilterExportProfileModal", sizeof("LootFilterExportProfileModal")));
    }
    const String_140035890 tDelete(Localize({ "DeleteProfile", 13 }));
    tItems.Add(tDelete, Message("PanelManager", "OpenPanel", "LootFilterDeleteProfileModal", sizeof("LootFilterDeleteProfileModal")));
    {
        Uninitialized tTitle;
        sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&tTitle), "", 0);
        sub_0000000140656EA0(reinterpret_cast<String_140035890*>(&tTitle), tItems, tMenu, 1);
    }
}
