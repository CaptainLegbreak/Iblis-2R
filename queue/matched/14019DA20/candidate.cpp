struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void invoke() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


struct Unit;
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void sub_000000014019E320(Widget*, Unit*); // 0x14019E320
struct Owner_14019E3D0;
struct Source_14019E3D0;
void sub_000000014019E3D0(Owner_14019E3D0* pThis, Source_14019E3D0* pSource);   // 0x000000014019E3D0

// 0x14019DA20
void sub_000000014019DA20(Widget* panel)
{
    sub_000000014019E320(panel, sub_000000014006B290(g_PlayerIndex));
    sub_000000014019E3D0((Owner_14019E3D0*)panel, (Source_14019E3D0*)(sub_000000014006B290(g_PlayerIndex)));
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
