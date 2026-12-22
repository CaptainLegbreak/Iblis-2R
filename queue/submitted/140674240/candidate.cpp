// Sets the widget's position when it accepts one (virtual check): on a change it stores the new position and, when
// it is the UI's current widget, refreshes it and restarts the timer; then makes its linked widget the UI's
// selection with this widget as the related one.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// non-original: an atomic load between the barriers of its header
template<class T> inline T LoadB(T r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct Point_140674240
{
    int x;
    int y;
};

struct Timer_14067A890;
struct Widget;
Widget* sub_00000001401E3850();   // 0x00000001401E3850
// iblis: differs the widget it returns holds the timer restarted here
void sub_000000014067A890(Timer_14067A890* pTimer);   // 0x000000014067A890
struct Registry;
struct SelectionWidget_14065D670;
void sub_000000014065D670(Registry* p, SelectionWidget_14065D670* active, SelectionWidget_14065D670* related);   // 0x000000014065D670

struct Owner_140674240
{
    char pad000[0x180];
    char tSelection[0x18];                  // 0x180
    SelectionWidget_14065D670* pSelected;   // 0x198
};

struct Control_140674240;
struct Linked_140674240
{
    char pad000[0x160];
    Control_140674240* pRelated;            // 0x160
};

struct Control_140674240
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12();
    virtual void Refresh();                 // 0x68
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual bool AcceptsPosition();         // 0x88

    bool SetPosition(Point_140674240 tPosition);

    char pad008[0x544 - 8];
    Point_140674240 tPosition;              // 0x544
    char pad54C[4];
    Linked_140674240* pLinked;              // 0x550
};

struct Holder_140674240
{
    char pad000[0x190];
    Control_140674240* pCurrent;            // 0x190
};

struct UI
{
    char pad[0xd0];
    Owner_140674240* group;                 // 0xD0
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910

// 0x0000000140674240
bool Control_140674240::SetPosition(Point_140674240 tNew)
{
    bool bAccepted = AcceptsPosition();
    if (bAccepted)
    {
        if (tPosition.x != LoadB(tNew.x) || tPosition.y != tNew.y)
        {
            struct W_pUI_1 { UI* v; }; W_pUI_1 w_pUI; w_pUI.v = g_0000000141EF6910; UI*& pUI = w_pUI.v;
            tPosition = tNew;
            if (reinterpret_cast<Holder_140674240*>(pUI->group)->pCurrent == this)
            {
                Refresh();
                Widget* pWidget = sub_00000001401E3850();
                if (pWidget)
                    sub_000000014067A890(reinterpret_cast<Timer_14067A890*>(pWidget));
            }
        }
        Owner_140674240* pOwner = g_0000000141EF6910->group;
        Linked_140674240* pLink; pLink = pLinked;
        if (pLink)
            pLink->pRelated = this;
        sub_000000014065D670(reinterpret_cast<Registry*>(pOwner->tSelection), reinterpret_cast<SelectionWidget_14065D670*>(pLink),
                             reinterpret_cast<SelectionWidget_14065D670*>(this));
        pOwner->pSelected = reinterpret_cast<SelectionWidget_14065D670*>(pLink);
    }
    return bAccepted;
}
