extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

struct sub_000000014064A660_View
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
struct sub_000000014064A660_Panel
{
    char _000[0x8C];
    unsigned int nTick;
    sub_000000014064A660_View view;
    char _098[0x228];
    bool bVisible;
};

// 0x000000014064A660
void sub_000000014064A660(sub_000000014064A660_Panel* pPanel)
{
    pPanel->nTick = GetTickCount();
    pPanel->view.Refresh();
    pPanel->view.SetVisible(pPanel->bVisible);
}
