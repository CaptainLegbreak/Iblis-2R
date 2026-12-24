// iblis: std:c++17
struct List_14049BE60 { char pad[0x58]; void** items; size_t count; };
struct View_14049BE60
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
    List_14049BE60* list;
    char padE0[0x68];
    int index;
};
struct State_14049BE60 { char pad[0xDC4]; int mode; };
struct Owner_14049B870
{
    char pad[0x170];
    State_14049BE60* state;
    void* pQueue;
    char pad180[0x80];
    bool dirty;
};
void sub_000000014049B870(Owner_14049B870*); // 0x14049B870
void sub_000000014049B8E0(Owner_14049B870*); // 0x14049B8E0
extern int g_0000000141D265A0;   // 0x0000000141D265A0
extern int g_0000000141D26560;   // 0x0000000141D26560

// 0x000000014049BE60
void sub_000000014049BE60(Owner_14049B870* p)
{
    sub_000000014049B870(p);
    sub_000000014049B8E0(p);
    if (!p->state->mode ? (*(unsigned long long*)&g_0000000141D26560) : (*(unsigned long long*)&g_0000000141D265A0))
    {
        auto view = static_cast<View_14049BE60*>(p->pQueue);
        int i = view->index;
        view->Select(i >= 0 && unsigned(i) < view->list->count ? view->list->items[i] : nullptr);
    }
    p->dirty = false;
}
