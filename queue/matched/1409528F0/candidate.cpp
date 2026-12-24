struct D2Interface14092C060Strc
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Notify(void* pArg);   // +0x20
};

extern D2Interface14092C060Strc* g_0000000141E36910;   // 0x0000000141E36910

// 0x00000001409528F0
void sub_00000001409528F0(D2Interface14092C060Strc* pThis)
{
    pThis->Notify(nullptr);
    g_0000000141E36910->Notify(pThis);
}
