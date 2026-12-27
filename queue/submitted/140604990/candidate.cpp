// Sets the widget's position when it accepts one (virtual check): on a change it stores the new position and, when
// it is the UI's current widget, refreshes it and restarts the timer; then makes its linked widget the UI's
// selection with this widget as the related one.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// non-original: an atomic load between the barriers of its header
template<class T> inline T LoadB(T r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
struct Point_140604990
{
    int x;
    int y;
};

struct Timer_14060AEF0;
struct Widget;
Widget* sub_00000001401A0FC0();   // 0x00000001401A0FC0
// iblis: differs the widget it returns holds the timer restarted here
void sub_000000014060AEF0(Timer_14060AEF0* pTimer);   // 0x000000014060AEF0
struct Registry;
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p, SelectionWidget_1405EDCB0* active, SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

struct Owner_140604990
{
    char pad000[0x180];
    char tSelection[0x18];                  // 0x180
    SelectionWidget_1405EDCB0* pSelected;   // 0x198
};

struct Control_140604990;
struct Linked_140604990
{
    char pad000[0x160];
    Control_140604990* pRelated;            // 0x160
};

struct Control_140604990
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12();
    virtual void Refresh();                 // 0x68
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual bool AcceptsPosition();         // 0x88

    bool SetPosition(Point_140604990 tPosition);

    char pad008[0x544 - 8];
    Point_140604990 tPosition;              // 0x544
    char pad54C[4];
    Linked_140604990* pLinked;              // 0x550
};

struct Holder_140604990
{
    char pad000[0x190];
    Control_140604990* pCurrent;            // 0x190
};

struct UI
{
    char pad[0xd0];
    Owner_140604990* group;                 // 0xD0
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8

// 0x0000000140604990
bool Control_140604990::SetPosition(Point_140604990 tNew)
{
    bool bAccepted = AcceptsPosition();
    if (bAccepted)
    {
        if (tPosition.x != LoadB(tNew.x) || tPosition.y != tNew.y)
        {
            struct W_pUI_1 { UI* v; }; W_pUI_1 w_pUI; w_pUI.v = g_0000000141E076A8; UI*& pUI = w_pUI.v;
            tPosition = tNew;
            if (reinterpret_cast<Holder_140604990*>(pUI->group)->pCurrent == this)
            {
                Refresh();
                Widget* pWidget = sub_00000001401A0FC0();
                if (pWidget)
                    sub_000000014060AEF0(reinterpret_cast<Timer_14060AEF0*>(pWidget));
            }
        }
        Owner_140604990* pOwner = g_0000000141E076A8->group;
        Linked_140604990* pLink; pLink = pLinked;
        if (pLink)
            pLink->pRelated = this;
        sub_00000001405EDCB0(reinterpret_cast<Registry*>(pOwner->tSelection), reinterpret_cast<SelectionWidget_1405EDCB0*>(pLink),
                             reinterpret_cast<SelectionWidget_1405EDCB0*>(this));
        pOwner->pSelected = reinterpret_cast<SelectionWidget_1405EDCB0*>(pLink);
    }
    return bAccepted;
}
