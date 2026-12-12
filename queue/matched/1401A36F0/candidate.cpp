struct Unit {
    unsigned int reserved[3];
    unsigned int mode;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void update() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};
extern int g_PlayerIndex; // 0x141EBE5EC
extern int g_0000000141EDB0CC; // 0x141EDB0CC
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_00000001401A2970(); // 0x1401A2970

// 0x1401A36F0
void sub_00000001401A36F0(Widget* panel)
{
    if (g_0000000141EDB0CC) {
        Unit* player = sub_0000000140073B10(g_PlayerIndex);
        if (!player || player->mode == 17)
            sub_00000001401A2970();
    }
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
}
