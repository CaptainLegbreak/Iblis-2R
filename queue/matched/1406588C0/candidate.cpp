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
struct Control {
    unsigned char pad[1402];
    bool inactive;
};
struct PairedControlPanel {
    unsigned char pad[1408];
    Widget* child;
    unsigned char gap[44];
    bool active;
    unsigned char gap2[699];
    Control first;
    unsigned char gap3[1301];
    Control second;
};
void sub_00000001405FE710(Control*); // 0x1405FE710

// 0x1406588C0
void sub_00000001406588C0(PairedControlPanel* panel)
{
    Control* first = &panel->first;
    first->inactive = true;
    sub_00000001405FE710(first);
    Control* second = &panel->second;
    second->inactive = true;
    sub_00000001405FE710(second);
    panel->active = false;
    panel->child->setEnabled(false);
    panel->child->setVisible(panel->active);
}
