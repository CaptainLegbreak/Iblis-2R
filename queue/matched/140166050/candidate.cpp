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
extern int g_PlayerIndex; // 0x141DD2314
extern int g_0000000141DEBE64; // 0x141DEBE64
Unit* sub_000000014006B290(int); // 0x14006B290
void sub_00000001401652E0(); // 0x1401652E0

// 0x140166050
void sub_0000000140166050(Widget* panel)
{
    if (g_0000000141DEBE64) {
        Unit* player = sub_000000014006B290(g_PlayerIndex);
        if (!player || player->mode == 17)
            sub_00000001401652E0();
    }
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
}
