struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void update() = 0;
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
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void slot23() = 0;
    virtual void slot24() = 0;
    virtual void slot25() = 0;
    virtual void slot26() = 0;
    virtual void slot27() = 0;
    virtual void refresh() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
    char reserved2[0x5B5 - 0x68];
    bool pressed;                  // 0x5B5
};
extern "C" __declspec(dllimport) int __stdcall GetKeyState(int nKey);

// 0x1406B6200
void sub_00000001406B6200(Widget* panel)
{
    if (panel->pressed && !((int)GetKeyState(1) & 0x8000))
        panel->pressed = false;
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
}
