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
struct Panel {
    unsigned char pad[408];
    Widget* rows[5];
    Widget* labels[5];
};
void sub_000000014067C070(Widget*, bool); // 0x14067C070

// 0x1401ED420
void sub_00000001401ED420(Panel* panel, int index, bool active)
{
    if (panel->labels[index]) {
        panel->labels[index]->setVisible(active);
        panel->labels[index]->setEnabled(active);
    }
    if (panel->rows[index]) {
        panel->rows[index]->setVisible(active);
        panel->rows[index]->setEnabled(active);
        sub_000000014067C070(panel->rows[index], active);
    }
}
