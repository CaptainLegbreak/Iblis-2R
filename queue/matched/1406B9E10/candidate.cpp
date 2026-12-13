extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct sub_00000001406B9E10_View
{
    virtual void Slot0();
    virtual void Refresh();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetVisible(bool bVisible);
};
struct sub_00000001406B9E10_Panel
{
    char _000[0x8C];
    unsigned int nTick;
    sub_00000001406B9E10_View view;
    char _098[0x228];
    bool bVisible;
};

// 0x00000001406B9E10
void sub_00000001406B9E10(sub_00000001406B9E10_Panel* pPanel)
{
    pPanel->nTick = GetTickCount();
    pPanel->view.Refresh();
    pPanel->view.SetVisible(pPanel->bVisible);
}
