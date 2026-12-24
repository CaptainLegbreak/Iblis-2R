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
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void releaseFocus() = 0;
    virtual void releaseHandle() = 0;
};
struct Registry {
    bool notify;
    Widget* current;
    Widget* handle;
};
struct SelectionWidget_1405EDCB0;
void sub_00000001405EDCB0(Registry* p,SelectionWidget_1405EDCB0* active,SelectionWidget_1405EDCB0* related);   // 0x00000001405EDCB0

// 0x00000001405EDC30
void sub_00000001405EDC30(Registry* registry, Widget* target)
{
    if (target) {
        if (registry->handle == target)
            sub_00000001405EDCB0(registry, (SelectionWidget_1405EDCB0*)registry->current, nullptr);
        return;
    }
    Widget* current = registry->current;
    Widget* handle = registry->handle;
    if (registry->notify) {
        registry->current = nullptr;
        registry->handle = nullptr;
        if (handle)
            handle->releaseHandle();
        if (current)
            current->releaseFocus();
    }
    registry->current = nullptr;
    registry->handle = nullptr;
}
