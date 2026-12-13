struct RepeatControl {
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
    virtual void slot16() = 0;
    virtual void slot17() = 0;
    virtual void slot18() = 0;
    virtual void slot19() = 0;
    virtual void slot20() = 0;
    virtual void slot21() = 0;
    virtual void slot22() = 0;
    virtual void repeat() = 0;
    unsigned char pad[1393];
    bool pending;
    unsigned char gap[1294];
    unsigned long interval;
    unsigned long lastTick;
};
struct FocusState {
    unsigned char pad[376];
    RepeatControl* selection;
};
struct UI {
    unsigned char pad[208];
    FocusState* group;
};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();
void sub_000000014066D170(void* pObject); // 0x000000014066D170

// 0x00000001406B6820
void sub_00000001406B6820(RepeatControl* control)
{
    if (control->pending && g_0000000141EF6910->group->selection == control) {
        if (!control->lastTick)
            control->lastTick = GetTickCount();
        if (GetTickCount() - control->lastTick >= control->interval) {
            control->repeat();
            control->lastTick = GetTickCount();
        }
    } else {
        control->lastTick = 0;
    }
    sub_000000014066D170(control);
}
