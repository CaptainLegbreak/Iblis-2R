// From the Codex lane's local work (Iblis-2R-contributor, 2026-12-12): equal then, resubmitted with today's names.
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void setVisible(bool) = 0;
    virtual void setEnabled(bool) = 0;
    unsigned char pad[73];
    bool visible;
};
struct Panel_14018A910 {
    unsigned char pad[1096];
    Widget* first;
    Widget* second;
};
struct UI;
extern UI* g_0000000141EF6910; // 0x141EF6910
extern const char g_0000000141719518[]; // 0x141719518
Widget* sub_000000014068FC60(UI*, const char*); // 0x14068FC60

// 0x14018A910
void sub_000000014018A910(Panel_14018A910* panel)
{
    if (panel->first) {
        panel->first->setVisible(false);
        panel->first->setEnabled(false);
    }
    if (panel->second) {
        panel->second->setVisible(false);
        panel->second->setEnabled(false);
    }
    Widget* other = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, g_0000000141719518) : nullptr;
    Widget* selected = other && other->visible ? panel->second : panel->first;
    if (selected) {
        selected->setVisible(true);
        selected->setEnabled(true);
    }
}
