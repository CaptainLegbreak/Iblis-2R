// iblis: std:c++17
struct List_1404E8740 { char pad[0x58]; void** items; size_t count; };
struct View_1404E8740
{
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void slot13() = 0;
    virtual void slot14() = 0;
    virtual void slot15() = 0;
    virtual void Select(void*) = 0;
    char pad[0xD0];
    List_1404E8740* list;
    char padE0[0x68];
    int index;
};
struct State_1404E8740 { char pad[0xDC4]; int mode; };
struct Owner_1404E80C0
{
    char pad[0x170];
    State_1404E8740* state;
    void* pQueue;
    char pad180[0x80];
    bool dirty;
};
void sub_00000001404E80C0(Owner_1404E80C0*); // 0x1404E80C0
void sub_00000001404E8130(Owner_1404E80C0*); // 0x1404E8130
extern int g_0000000141E15820;   // 0x0000000141E15820
// iblis: differs The conditional selection reads a 64-bit count.
extern int g_0000000141E157E0;   // 0x0000000141E157E0
// iblis: differs The conditional selection reads a 64-bit count.

// 0x00000001404E8740
void sub_00000001404E8740(Owner_1404E80C0* p)
{
    sub_00000001404E80C0(p);
    sub_00000001404E8130(p);
    if (!p->state->mode ? (*(unsigned long long*)&g_0000000141E157E0) : (*(unsigned long long*)&g_0000000141E15820))
    {
        auto view = static_cast<View_1404E8740*>(p->pQueue);
        int i = view->index;
        view->Select(i >= 0 && unsigned(i) < view->list->count ? view->list->items[i] : nullptr);
    }
    p->dirty = false;
}
