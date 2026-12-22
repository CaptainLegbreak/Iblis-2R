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
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_00000001401E0C00(Widget*, Unit*); // 0x1401E0C00
struct Owner_1401E0CB0;
struct Source_1401E0CB0;
void sub_00000001401E0CB0(Owner_1401E0CB0* pThis, Source_1401E0CB0* pSource);   // 0x00000001401E0CB0

// 0x1401E0380
void sub_00000001401E0380(Widget* panel)
{
    sub_00000001401E0C00(panel, sub_0000000140073B10(g_PlayerIndex));
    sub_00000001401E0CB0((Owner_1401E0CB0*)panel, (Source_1401E0CB0*)(sub_0000000140073B10(g_PlayerIndex)));
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
