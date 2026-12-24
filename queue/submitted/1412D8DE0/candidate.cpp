struct Listener_1412D8DE0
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

struct View_1412D8DE0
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

struct Event_1412D8DE0
{
    char pad00[0x38];
    unsigned int nId;                       // 0x38
};

struct Owner_1412D8DE0
{
    char pad00[0x20];
    View_1412D8DE0* pView;                  // 0x20
    char pad28[0x18];
    Listener_1412D8DE0 listener;            // 0x40
    char pad48[0x360 - 0x48];
    bool bPending;                          // 0x360
};

// 0x00000001412D8DE0
void sub_00000001412D8DE0(Owner_1412D8DE0* pOwner, const Event_1412D8DE0* pEvent)
{
    pOwner->listener.Notify(0x300000000ull + pEvent->nId, "[INTERNAL] Session with D2R services unexpectedly ended.");
    pOwner->bPending = false;
    pOwner->pView->Refresh();
}
