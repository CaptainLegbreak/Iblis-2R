extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct Listener_141364DD0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Notify(unsigned long long nKey, const char* szName);
};

struct View_141364DD0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Refresh();
};

struct Event_141364DD0
{
    char pad00[0x38];
    unsigned int nId;                       // 0x38
};

struct Owner_141364DD0
{
    char pad00[0x20];
    View_141364DD0* pView;                  // 0x20
    char pad28[0x18];
    Listener_141364DD0 listener;            // 0x40
    char pad48[0x368 - 0x48];
    bool bPending;                          // 0x368
};

// 0x0000000141364DD0
void sub_0000000141364DD0(Owner_141364DD0* pOwner, const Event_141364DD0* pEvent)
{
    pOwner->listener.Notify(0x300000000ull + pEvent->nId, g_00000001415F6C40);
    pOwner->bPending = false;
    pOwner->pView->Refresh();
}
