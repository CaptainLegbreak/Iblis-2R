extern "C" unsigned long long strlen(const char* pString);
#pragma intrinsic(strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    bool empty() const { return nSize == 0; }
    const char* c_str() const { return pData; }
};
String_1400357E0* sub_000000014005ECC0(String_1400357E0* pString, const char* pFormat, ...);   // 0x000000014005ECC0

struct StringView_1401A9400
{
    const char* pData;          // 0x00
    unsigned long long nSize;   // 0x08
};
void* StrGetStringByKey(const StringView_1401A9400* pName);   // 0x0000000140477D70
// iblis: differs the same object under the type this unit uses

struct Point
{
    int x;
    int y;
};
struct Widget
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Draw();                    // slot 3

    char pad8[0x50 - 8];
    bool active;                            // 0x50
    bool visible;                           // 0x51
    char pad52[6];
    Widget** ppChildren;                    // 0x58
    unsigned long long nChildren;           // 0x60

    Widget** begin() { return ppChildren; }
    Widget** end() { return ppChildren + nChildren; }
};
struct Rect_140603F60
{
    int x;
    int y;
    int w;
    int h;
};
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
// non-original: local class linkage exposes verified callee register contracts without changing their physical ABI.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x00000001405F8000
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
// 0x0000000140154A90 with its recorded body: the caller keeps a value in r10 across it.
// Returns scaled dimensions from the selected local or parent rectangle.
__declspec(noinline)
// 0x0000000140154A90
D2UIPointStrc D2UIWidgetStrc::sub_0000000140154A90()const {auto p=this;float scale=(p->pParent?sub_0000000140154A50((sub_0000000140154A50_Node*)p->pParent):1.0f)*p->fScale;D2UIRectStrc rect=InlineRect_140154A90(p);const D2UIPointStrc size=rect.tSize;D2UIPointStrc result;result.nX=(int)(size.nX*scale);result.nY=(int)(size.nY*scale);
// non-original: return the temporary as an lvalue to retain its observed final packed copy.
return static_cast<const D2UIPointStrc&>(result);}

}

struct Map_1400932B0;
unsigned char sub_00000001400932B0(const Map_1400932B0* pMap, unsigned long long nKey);   // 0x00000001400932B0
extern void* g_0000000141E076B0;   // 0x0000000141E076B0
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
Widget* sub_000000014019EA10(Widget* pRoot);   // 0x000000014019EA10
Widget* sub_000000014019EB30(Widget* pRoot);   // 0x000000014019EB30
const char* sub_0000000140130AE0(unsigned int nAction, bool bFlags);   // 0x0000000140130AE0
Widget* sub_00000001401A0FC0();   // 0x00000001401A0FC0
struct Style_140603A00;
extern Style_140603A00 g_00000001419991D0;   // 0x00000001419991D0
void sub_000000014060A1C0(Widget* pTooltip, const char* szName, Rect_140603F60 tRect, void* pText, const char* szText);   // 0x000000014060A1C0

inline Rect_140603F60 GetScreenRect_14019D600(Widget* pWidget)
{
    Point tPositionBuffer;
    const Point tPosition = *PositionPhysical_140C87220(reinterpret_cast<Widget_1405F8380*>(pWidget), &tPositionBuffer);
    D2UIPointStrc tSize;
    tSize = reinterpret_cast<const D2UIWidgetStrc*>(pWidget)->sub_0000000140154A90();
    Rect_140603F60 tRect = {tPosition.x, tPosition.y, tSize.nX, tSize.nY};
    return tRect;
}

inline unsigned long long TextLength(const char* psz) { return *psz ? strlen(psz) : 0; }
__forceinline const char* GetText(StringView_1401A9400 tName)
{
    return (const char*)StrGetStringByKey(&tName);
}
inline void Append(String_1400357E0& tString, const char* psz) { tString.append(psz, TextLength(psz)); }
inline bool FEATURES_IsEnabled_22() { return g_0000000141DDF016; }
inline void ShowTooltip(const char* szText, Rect_140603F60 tRect)
{
    if (strlen(szText))
    {
        Widget* pTooltip = sub_00000001401A0FC0();
        if (pTooltip)
            sub_000000014060A1C0(pTooltip, szText, tRect, &g_00000001419991D0, "");
    }
}

// The weapon swap buttons: a tooltip with the key that swaps on the one in use; then the children draw theirs.
// 0x000000014019D600
void sub_000000014019D600(Widget* pPanel)
{
    if (FEATURES_IsEnabled_22() && !sub_00000001400932B0((const Map_1400932B0*)g_0000000141E076B0, 0x58A6C9ACC4942E9Cull))
        return;
    Widget* pArm = sub_000000014019EA10(pPanel);
    if (!pArm)
        pArm = sub_000000014019EB30(pPanel);
    if (pArm)
    {
        String_1400357E0 tText;
        Append(tText, GetText({ "Cfgswapweapons", 14 }));
        const char* szKey = sub_0000000140130AE0(44, true);
        if (szKey)
        {
            const char* szFormat = GetText({ "minipanelspecial", 16 });
            sub_000000014005ECC0(&tText, szFormat, szKey);
        }
        Rect_140603F60 tRect = GetScreenRect_14019D600(pArm);
        ShowTooltip(tText.c_str(), tRect);
    }
    if (pPanel->visible)
        for (Widget* pChild : *pPanel)
            if (pChild->visible)
                pChild->Draw();
}
