struct Listener_14078ABE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Notify(void* pSender, void* pEvent, int nCode);   // 0x10
};

struct Hub_14078ABE0
{
    char pad0[0x70];
    Listener_14078ABE0** ppListeners;   // 0x70
    unsigned int nListeners;            // 0x78
};

// Passes the event on to every listener.
// 0x000000014078ABE0
void sub_000000014078ABE0(Hub_14078ABE0* pHub, void* pSender, void* pEvent, int nCode)
{
    for (unsigned int i = 0; i < pHub->nListeners; ++i)
        pHub->ppListeners[i]->Notify(pSender, pEvent, nCode);
}
