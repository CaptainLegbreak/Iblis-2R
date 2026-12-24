#include <cstring>
#include <emmintrin.h>
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
 __declspec(noinline)
 D2UIPointStrc sub_0000000140154A90()const;
};
struct sub_0000000140154A50_Node {char unk0x00[0x30];sub_0000000140154A50_Node* pParent;char unk0x38[0x48];float fScale;};
__declspec(noinline)
static float sub_0000000140154A50(sub_0000000140154A50_Node* p); // 0x0000000140154A50
// Actual verified recursive scale body; internal noinline exposes its real preserved-register set.
__declspec(noinline)
// 0x0000000140154A50
static float sub_0000000140154A50(sub_0000000140154A50_Node* p){return (p->pParent?sub_0000000140154A50(p->pParent):1.0f)*p->fScale;}
// Actual verified member body; local type linkage exposes its preserved-register set.
__declspec(noinline)
// 0x00000001405F8000
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
// non-original: one call-site copy of verified GetRect retains the original LTCG inline level; parent recursion calls the real compared member.
__forceinline D2UIRectStrc InlineRect_140154A90(const D2UIWidgetStrc* p){if(p->bFitToParent){const auto parent=p->pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return p->tRect;}
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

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
// FNV-1a over a string, one character a step (the compiler folds the first step into the seed at each call).
// 0x000000014005FAB0
inline unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash)
{
    return *pString ? sub_000000014005FAB0(pString + 1, (nHash ^ (unsigned char)*pString) * 0x100000001B3ull) : nHash;
}
struct HashedName
{
    unsigned long long nHash;               // 0x00

    __forceinline HashedName(const char* szName) : nHash(sub_000000014005FAB0(szName, 0xCBF29CE484222325ull)) {}
};
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0* pBuffer, const void* pSource, unsigned long long nSize);   // 0x00000001405E7EA0
struct StringView
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
const char* sub_0000000140477D70(const StringView* pName);   // 0x0000000140477D70
// iblis: differs the same function, seen through the types this unit names
__forceinline const char* Localize(const StringView& tKey) { return sub_0000000140477D70(&tKey); }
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
    __forceinline String_1400357E0(const char* pText);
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
__forceinline String_1400357E0::String_1400357E0(const char* pText, unsigned long long nLength)
{
    sub_000000014005CDB0(this, pText, nLength);
}
__forceinline String_1400357E0::String_1400357E0(const char* pText)
{
    sub_000000014005CDB0(this, pText, *pText ? strlen(pText) : 0);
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
        auto nEvent = sub_000000014005FAB0(szMessage, 0xCBF29CE484222325ull);
        auto nManager = sub_000000014005FAB0(szPanel, 0xCBF29CE484222325ull);
        pData = nullptr;
        bDefault = true;
        nPanel = nManager;
        nMessage = nEvent;
        sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(this), szData, nSize);
        bDefault = true;
    }
    __forceinline ~Message()
    {
        if (pData)
            (&g_0000000141998D18)->Free(pData);
    }
};
struct Item_14063EEB0;
struct Vector_14063EEB0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Vector_14063EEB0() : pData(nullptr), nSize(0), nCapacity(0) {}
    void PushBack(Item_14063EEB0&& tValue);   // 0x000000014063EEB0
};
struct Array_14005CE30
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Array_14005CE30() : pData(nullptr), nSize(0), nCapacity(0) {}
    void Append(const String_1400357E0& tValue);   // 0x000000014009FDE0
};
struct DynArray;
void sub_000000014005CC40(DynArray* pArray);   // 0x000000014005CC40
struct Array_1405EB510;
void sub_00000001405EB510(Array_1405EB510* pThis);   // 0x00000001405EB510
// The lines of a context menu and what each of them sends.
struct ContextMenuItems
{
    struct Names : Array_14005CE30
    {
        __forceinline ~Names() { sub_000000014005CC40(reinterpret_cast<DynArray*>(this)); }
    } tNames;                               // 0x00
    struct Messages : Vector_14063EEB0
    {
        __forceinline ~Messages() { sub_00000001405EB510(reinterpret_cast<Array_1405EB510*>(this)); }
    } tMessages;                            // 0x18

    __forceinline void Add(const String_1400357E0& tName, Message&& tMessage)
    {
        tNames.Append(tName);
        tMessages.PushBack(reinterpret_cast<Item_14063EEB0&&>(tMessage));
    }
};
struct Uninitialized
{
    char aBytes[0x28];                      // a string that the function called with it destroys
};
struct Point;
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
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
void sub_00000001405E7560(String_1400357E0* pTitle, const ContextMenuItems& tItems, Position tPosition, int nAlign);   // 0x00000001405E7560
struct Widget;
struct LootFilterProfilePanel
{
    char unk0x000[0x180];
    Widget* m_profileOptionsButton;         // 0x180

    void OpenProfileOptions();
};

// Opens the menu with what can be done with a profile next to its button.
// 0x0000000140C4E350
void LootFilterProfilePanel::OpenProfileOptions()
{
    Widget* const pButton = m_profileOptionsButton;
    if (!pButton)
        return;
    Position tMenu;
    Position tPosition = *reinterpret_cast<Position*>(PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(pButton), reinterpret_cast<Point*>(&tMenu)));
    Extent tSize = reinterpret_cast<const Extent&>(static_cast<const D2UIPointStrc&>(reinterpret_cast<const D2UIWidgetStrc*>(pButton)->sub_0000000140154A90()));
    const Extent tHalf = { tSize.nWidth, tSize.nHeight / 2 };
    tPosition.x += tHalf.nWidth;
    tPosition.y += tHalf.nHeight;
    tMenu = tPosition;
    ContextMenuItems tItems;
    const String_1400357E0 tRename(Localize({ "RenameProfile", 13 }));
    tItems.Add(tRename, Message("PanelManager", "OpenPanel", "LootFilterRenameProfileModal", sizeof("LootFilterRenameProfileModal")));
    {
        const String_1400357E0 tShare(Localize({ "ShareProfile", 12 }));
        tItems.Add(tShare, Message("PanelManager", "OpenPanel", "LootFilterExportProfileModal", sizeof("LootFilterExportProfileModal")));
    }
    const String_1400357E0 tDelete(Localize({ "DeleteProfile", 13 }));
    tItems.Add(tDelete, Message("PanelManager", "OpenPanel", "LootFilterDeleteProfileModal", sizeof("LootFilterDeleteProfileModal")));
    {
        Uninitialized tTitle;
        sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&tTitle), "", 0);
        sub_00000001405E7560(reinterpret_cast<String_1400357E0*>(&tTitle), tItems, tMenu, 1);
    }
}
