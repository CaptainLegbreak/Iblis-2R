// iblis: std:c++17
// Forwards one call to every listener the owner holds (virtual slot 3).
struct sub_000000014078AC50_Listener
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Notify(void* pArg, unsigned int nArg);
};

struct sub_000000014078AC50_Owner
{
    char pad0x00[0x70];
    sub_000000014078AC50_Listener** ppListeners;   // +0x70
    unsigned int nListeners;                         // +0x78
};

// 0x000000014078AC50
void sub_000000014078AC50(sub_000000014078AC50_Owner* pOwner, void* pArg, unsigned int nArg)
{
    for (unsigned int i = 0; i < pOwner->nListeners; ++i)
    {
        pOwner->ppListeners[i]->Notify(pArg, nArg);
    }
}
