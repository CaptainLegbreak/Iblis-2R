// iblis: std:c++17
#include <optional>
struct Unit;
struct EnumType_0000000140122310
{
    char pad00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001401D9700();   // 0x00000001401D9700

struct Point_14019BC80 { int nX; int nY; };
struct Widget_14019BC80
{
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void V50();
    virtual EnumType_0000000140122310* GetType();   // +0x58
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88();
    virtual const int* GetHovered(int* pResult, Point_14019BC80 tMouse);   // +0x90
    virtual void V98(); virtual void VA0(); virtual void VA8();
    virtual void VB0();
    virtual void GetItemPosition(Point_14019BC80* pPosition, Unit* pItem);   // +0xB8
    virtual void VC0(); virtual void VC8();
    virtual void PickUpAt(Point_14019BC80* pPosition, bool b);   // +0xD0

    char pad008[0x53C];
    int n544;                               // 0x544
    char pad548[0x78];
    int nGrids;                             // 0x5C0
};
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DDF01E;   // 0x0000000141DDF01E
extern bool g_0000000141DDF001;   // 0x0000000141DDF001
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
int sub_00000001400AE610(Unit* p);   // 0x00000001400AE610
bool sub_000000014013B2F0(void* pContext, bool bForce);   // 0x000000014013B2F0
void sub_000000014013B690(Unit* pItem, bool b, const std::optional<int>& tTarget);   // 0x000000014013B690
bool sub_0000000140139C30(void* pTarget);   // 0x0000000140139C30
void sub_00000001401B22F0(Widget_14019BC80* pThis, Unit* pItem);   // 0x00000001401B22F0
// iblis: differs the panel under the name that this unit gives it
bool sub_000000014013BFC0();   // 0x000000014013BFC0
bool sub_000000014013BDA0(void* pObject);   // 0x000000014013BDA0
void sub_000000014013BE60(Unit* pItem);   // 0x000000014013BE60
bool sub_000000014013C4B0(Unit* pItem, int nMask);   // 0x000000014013C4B0
void INV_ClickGridItem(void* pItem, int nMask);   // 0x000000014013C5F0
bool sub_000000014013D160(unsigned char nSlot, Unit* pTarget, const std::optional<int>& tRequest);   // 0x000000014013D160
// iblis: differs the request is the empty std::optional<int> the caller hands over
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

struct Panel_14019BC80
{
    char pad00[0x178];
    Widget_14019BC80* pGrid;                // 0x178
};
struct UI
{
    char pad00[0xD0];
    Panel_14019BC80* group;                   // 0xD0
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern Point_14019BC80 g_0000000141DEBB30;   // 0x0000000141DEBB30
// iblis: differs the mouse position, both numbers of it, which goes by value to the slot function
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141E99E90[];   // 0x0000000141E99E90
// iblis: differs only the address of the first set is needed here
struct Set_1400BD770;
bool sub_00000001400BD770(const Set_1400BD770* pSets, unsigned int nIndex, int nKey);   // 0x00000001400BD770
void sub_0000000140135760();   // 0x0000000140135760
// iblis: differs the static's constructor; LTCG folded its this pointer to the global
void sub_00000001415222E0();   // 0x00000001415222E0
extern "C" int atexit(void (*)());
struct Tables_14019BC80 { Tables_14019BC80() { sub_0000000140135760(); atexit(sub_00000001415222E0); } };
static __forceinline bool TestTable(int nKey)
{
    static Tables_14019BC80 tTables;
    return sub_00000001400BD770((const Set_1400BD770*)g_0000000141E99E90, g_PlayerIndex, nKey);
}
static __forceinline int GetSlot(Widget_14019BC80* pThis)
{
    int nHovered;
    return *(g_0000000141DEBB2D ? &pThis->n544 : pThis->GetHovered(&nHovered, g_0000000141DEBB30));
}
void sub_000000014019AF50(Widget_14019BC80* pThis, int nSlot, bool bAll);   // 0x000000014019AF50
// iblis: differs the panel under the name that this unit gives it, and the flag as a bool

static __forceinline Widget_14019BC80* CastToOwnType(Widget_14019BC80* pWidget)
{
    if (!pWidget)
        return nullptr;
    EnumType_0000000140122310* const pWanted = sub_00000001401D9700();
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}
static __forceinline bool CanPickUp(Unit* pItem) { return sub_000000014013D160(0, pItem, std::nullopt) && !g_0000000141DDF016; }

// A quick click on an item of the panel: sell it, move it, drop it on another panel or pick it up, whichever the open panels allow; the error sound otherwise.
// 0x000000014019BC80
void sub_000000014019BC80(Widget_14019BC80* pThis, Unit* pItem)
{
    if (g_0000000141E076A8->group->pGrid == pThis)
    {
        const int nSlot = GetSlot(pThis);
        if (nSlot >= 0)
        {
            bool bAll = sub_000000014013BDA0(pItem);
            if (!g_0000000141DDF01E)
                bAll = bAll && TestTable(0x400);
            return sub_000000014019AF50(pThis, nSlot, bAll);
        }
    }
    bool bHandled = false;
    if (pItem && !sub_00000001400AE610(pItem))
    {
        Point_14019BC80 tPosition;
        pThis->GetItemPosition(&tPosition, pItem);
        const bool bOwn = CastToOwnType(pThis) != nullptr;
        if (g_0000000141DCF25F)
        {
            if (!bOwn && sub_000000014013B2F0(pItem, false))
            {
                sub_000000014013B690(pItem, true, std::nullopt);
                bHandled = true;
            }
            else if (!bOwn && sub_0000000140139C30(pItem))
            {
                sub_00000001401B22F0(pThis, pItem);
                bHandled = true;
            }
            else if ((g_0000000141DDF01E || sub_000000014013BFC0()) && sub_000000014013BDA0(pItem))
            {
                sub_000000014013BE60(pItem);
                bHandled = true;
            }
            else if (sub_000000014013C4B0(pItem, pThis->nGrids))
            {
                INV_ClickGridItem(pItem, pThis->nGrids);
                bHandled = true;
            }
            else if (g_0000000141DDF001 && CanPickUp(pItem) && bOwn)
            {
                pThis->PickUpAt(&tPosition, false);
                bHandled = true;
            }
        }
    }
    if (!bHandled)
        SOUNDINST_PlaySound(3, nullptr, nullptr, nullptr, false);
}
