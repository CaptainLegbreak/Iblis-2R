struct Widget_140611D70 {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8();
    virtual void SetActive(bool bValue);    // vtable +0x48
    virtual void SetVisible(bool bValue);   // vtable +0x50
    char _unk0x08[0x50];
    Widget_140611D70** begin;               // +0x58
    unsigned long long count;               // +0x60
};
Widget_140611D70* UI_FindDescendantByName(Widget_140611D70* pRoot, const char* szName);   // 0x00000001405F7CC0
// iblis: differs this unit's own view of the types; same registers and sizes

// Finds the "AutoSuggestContainer" child of pRoot and pushes bValue into both
// state setters of each of its children, then of the container itself.
// 0x0000000140611D70
void sub_0000000140611D70(Widget_140611D70* pRoot, bool bValue)
{
    Widget_140611D70* pContainer = UI_FindDescendantByName(pRoot, "AutoSuggestContainer");
    if (!pContainer)
        return;
    Widget_140611D70** ppEnd = pContainer->begin + pContainer->count;
    [&]() -> void
    {
        for (Widget_140611D70** ppChild = pContainer->begin; ppChild != ppEnd; ++ppChild) {
            (*ppChild)->SetActive(bValue);
            (*ppChild)->SetVisible(bValue);
        }
        pContainer->SetActive(bValue);
        pContainer->SetVisible(bValue);
    }();
}
