struct Listener_1407FBD00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Notify(void* pSender, void* pEvent, int nCode);   // 0x10
};

struct Hub_1407FBD00
{
    char pad0[0x70];
    Listener_1407FBD00** ppListeners;   // 0x70
    unsigned int nListeners;            // 0x78
};

// Passes the event on to every listener.
// 0x00000001407FBD00
void sub_00000001407FBD00(Hub_1407FBD00* pHub, void* pSender, void* pEvent, int nCode)
{
    for (unsigned int i = 0; i < pHub->nListeners; ++i)
        pHub->ppListeners[i]->Notify(pSender, pEvent, nCode);
}
