// iblis: std:c++17
#include <optional>
struct Unit;
struct EnumType_0000000140122310
{
    char pad00[0x10];
    EnumType_0000000140122310* pBase;       // 0x10
};
EnumType_0000000140122310* sub_00000001401D9700();   // 0x00000001401D9700

struct Point_1401B2B60 { int nX; int nY; };
struct Widget_1401B2B60
{
    virtual void V00(); virtual void V08(); virtual void V10(); virtual void V18(); virtual void V20();
    virtual void V28(); virtual void V30(); virtual void V38(); virtual void V40(); virtual void V48();
    virtual void V50();
    virtual EnumType_0000000140122310* GetType();   // +0x58
    virtual void V60(); virtual void V68(); virtual void V70(); virtual void V78(); virtual void V80();
    virtual void V88(); virtual void V90(); virtual void V98(); virtual void VA0(); virtual void VA8();
    virtual void VB0();
    virtual void GetItemPosition(Point_1401B2B60* pPosition, Unit* pItem);   // +0xB8
    virtual void VC0(); virtual void VC8();
    virtual void PickUpAt(Point_1401B2B60* pPosition, bool b);   // +0xD0

    char pad008[0x5B8];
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
void sub_00000001401B22F0(Widget_1401B2B60* pThis, Unit* pItem);   // 0x00000001401B22F0
bool sub_000000014013BFC0();   // 0x000000014013BFC0
bool sub_000000014013BDA0(void* pObject);   // 0x000000014013BDA0
void sub_000000014013BE60(Unit* pItem);   // 0x000000014013BE60
bool sub_000000014013C4B0(Unit* pItem, int nMask);   // 0x000000014013C4B0
void INV_ClickGridItem(void* pItem, int nMask);   // 0x000000014013C5F0
bool sub_000000014013D160(unsigned char nSlot, Unit* pTarget, const std::optional<int>& tRequest);   // 0x000000014013D160
// iblis: differs the request is the empty std::optional<int> the caller hands over
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180

static __forceinline Widget_1401B2B60* CastToOwnType(Widget_1401B2B60* pWidget)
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
// 0x00000001401B2B60
void sub_00000001401B2B60(Widget_1401B2B60* pThis, Unit* pItem)
{
    bool bHandled = false;
    if (pItem && !sub_00000001400AE610(pItem))
    {
        Point_1401B2B60 tPosition;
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
