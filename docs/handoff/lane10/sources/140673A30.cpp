#include "D2R/Allocator.h"

unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

// The compiler folds the first FNV-1a step for literal event names.
inline unsigned long long HashName(const char* pName)
{
    return sub_00000001400649B0(pName + 1, (0xCBF29CE484222325ull ^ (unsigned char)*pName) * 0x100000001B3ull);
}

struct Point
{
    int x;                                             // +0x00
    int y;                                             // +0x04
};
struct Input_140673A30
{
    int nKind;                                         // +0x00
    int nX;                                            // +0x04
    int nY;                                            // +0x08
};
struct Event_140CCA320
{
    unsigned long long nManager;                       // +0x00
    unsigned long long nEvent;                         // +0x08
    void* pData;                                       // +0x10
    bool bFlag;                                        // +0x18
};
struct Widget;
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
// iblis: differs the widget dispatcher takes the event as well

struct SelectionWidget_14065D670;
struct SelectionGroup_14065D670
{
    SelectionWidget_14065D670* pActive;                // +0x00
    SelectionWidget_14065D670* pRelated;               // +0x08
    SelectionWidget_14065D670* pHeld;                  // +0x10
};
struct Owner_14065D120
{
    char _unk0x000[0x168];
    SelectionGroup_14065D670 tSelection;               // +0x168
};
struct UI
{
    char _unk0x00[0xB8];
    bool pending;                                      // +0xB8
    char _unk0xB9[0xD0 - 0xB9];
    Owner_14065D120* group;                            // +0xD0
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
void sub_000000014065D670(SelectionGroup_14065D670*, SelectionWidget_14065D670*, SelectionWidget_14065D670*);   // 0x000000014065D670

struct Grid_140673A30
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual bool Contains(Point tAt);                  // 0x40
    virtual void Slot09(); virtual void Slot10(); virtual void Slot11(); virtual void Slot12();
    virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual bool CanSelect(Point tAt);                 // 0x88
    virtual void ToLocal(Point& tLocal, Point tAt);    // 0x90
    char _unk0x008[0x550 - 0x8];
    SelectionWidget_14065D670* pRelated;               // +0x550

    void OnEvent(Event_140CCA320* pEvent);
};

// Follows the mouse: moving over the grid selects it, and a click on it while it is held marks the screen as used.
// 0x140673A30
void Grid_140673A30::OnEvent(Event_140CCA320* pEvent)
{
    sub_00000001406678E0(reinterpret_cast<Widget*>(this), pEvent);
    if (pEvent->nManager != HashName("InputMessage"))
        return;
    const unsigned long long nMove = HashName("MouseMove");
    UI* const pUI = g_0000000141EF6910;
    if (pEvent->nEvent == nMove && !pUI->group->tSelection.pHeld)
    {
        const Input_140673A30* const pInput = static_cast<const Input_140673A30*>(pEvent->pData);
        Point tAt;
        tAt.x = pInput->nX;
        tAt.y = pInput->nY;
        const Point tPoint = tAt;
        if (Contains(tPoint))
        {
            ToLocal(tAt, tPoint);
            if (CanSelect(tAt))
                sub_000000014065D670(&g_0000000141EF6910->group->tSelection, pRelated, reinterpret_cast<SelectionWidget_14065D670*>(this));
        }
    }
    else if ((pEvent->nEvent == HashName("LeftMouseButtonDown") || pEvent->nEvent == HashName("RightMouseButtonDown"))
        && pUI->group->tSelection.pHeld == reinterpret_cast<SelectionWidget_14065D670*>(this))
    {
        pUI->pending = true;
    }
}
