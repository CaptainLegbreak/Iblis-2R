#include <math.h>
struct Size_140C8CF00
{
    int nX, nY;
    int nWidth, nHeight;
};
struct Layout_140C8CF00
{
    char pad00[0x52];
    bool bEmpty;                            // 0x52
    char pad53[0x70 - 0x53];
    Size_140C8CF00 tSize;                          // 0x70

    Size_140C8CF00 GetSize() const
    {
        if (bEmpty)
            return Size_140C8CF00{ 0, 0, 0, 0 };
        return tSize;
    }
};
struct ScrollBar_140C8CF00;
struct Selected_140C8CF00
{
    int nIndex;                             // 0x00
    bool bSet;                              // 0x04

    Selected_140C8CF00(const Selected_140C8CF00& tOther) : bSet(tOther.bSet)
    {
        if (bSet)
            nIndex = tOther.nIndex;
    }
};
struct List_140C8CF00
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Fill(int nIndex);         // 0x98
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void Clear();                   // 0xB0
    virtual void SlotB8();
    virtual int GetCount();                 // 0xC0

    char pad008[0xB8];
    ScrollBar_140C8CF00* pScrollBar;               // 0x0C0
    char pad0C8[0x10];
    Layout_140C8CF00* pLayout;                     // 0x0D8
    char pad0E0[0x38];
    Selected_140C8CF00 tSelected;            // 0x118
};
int sub_00000001406407E0(List_140C8CF00* pList);   // 0x00000001406407E0
struct Widget;
void sub_0000000140619300(Widget* pScrollBar, float fRatio, bool bManual);   // 0x0000000140619300
void sub_0000000140640950(List_140C8CF00* pList, float fScroll);   // 0x0000000140640950
void sub_00000001406420D0(void* pOwner, int nIndex, void* pArg1, void* pArg2);   // 0x00000001406420D0

struct Keep_140C8CF00
{
    List_140C8CF00* pList;                  // 0x00
    Selected_140C8CF00 tSelected;           // 0x08

    Keep_140C8CF00(List_140C8CF00* p) : pList(p), tSelected(p->tSelected) {}
    Keep_140C8CF00(List_140C8CF00* p, const Selected_140C8CF00& t) : pList(p), tSelected(t) {}
};
inline Selected_140C8CF00 Get(List_140C8CF00* p) { return p->tSelected; }
inline Selected_140C8CF00 Get2(List_140C8CF00* p) { Selected_140C8CF00 t = p->tSelected; Selected_140C8CF00 u = t; return u; }
inline void Pick(List_140C8CF00* p, Selected_140C8CF00 t, int nCount) { if (t.bSet && t.nIndex >= 0 && t.nIndex < nCount) sub_00000001406420D0(p, t.nIndex, nullptr, reinterpret_cast<void*>(2)); }
inline void Pick2(List_140C8CF00* p, const Selected_140C8CF00& t, int nCount) { if (t.bSet) { const int n = t.nIndex; if (n >= 0 && n < nCount) sub_00000001406420D0(p, n, nullptr, reinterpret_cast<void*>(2)); } }
// Fills the list again and keeps its place and the entry that was picked.
// 0x0000000140C8CF00
void sub_0000000140C8CF00(List_140C8CF00* pList)
{
    const int nCount = pList->GetCount();
    const Keep_140C8CF00 tKeep(pList);
    int nHeight = pList->pLayout->GetSize().nY;
    const int nBefore = sub_00000001406407E0(pList);
    pList->Clear();
    for (int i = 0; i < nCount; ++i)
        pList->Fill(i);
    const int nAfter = sub_00000001406407E0(pList);
    float fScroll = 0.0f;
    const float fAfter = static_cast<float>(nAfter);
    if (fAfter != 0.0f)
    {
        if (nBefore < 0 && nAfter >= 0)
            nHeight = pList->pLayout->GetSize().nY;
        fScroll = fabsf(static_cast<float>(nHeight) / fAfter);
    }
    if (pList->pScrollBar)
        sub_0000000140619300(reinterpret_cast<Widget*>(pList->pScrollBar), fScroll, true);
    else
        sub_0000000140640950(pList, fScroll);
    const Selected_140C8CF00& r = tKeep.tSelected;
    if (r.bSet && tKeep.tSelected.nIndex >= 0 && tKeep.tSelected.nIndex < nCount)
        sub_00000001406420D0(tKeep.pList, tKeep.tSelected.nIndex, nullptr, reinterpret_cast<void*>(2));
}
