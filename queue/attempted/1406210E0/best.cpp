struct Owner_1406210E0;

struct Listener_1406210E0
{
    void (*pfnCallback)(void* pContext, Owner_1406210E0* pOwner, int nEvent);   // 0x00
    void* pContext;                                                             // 0x08
};

struct Notifier_140554A70
{
    char aPad00[0x38];
    struct Listeners
    {
        Listener_1406210E0* pBegin;   // 0x38
        Listener_1406210E0* pEnd;     // 0x40

        Listener_1406210E0* begin() { return pBegin; }
        Listener_1406210E0* end() { return pEnd; }
    } tListeners;
};

Notifier_140554A70* sub_00000001405AB790();                                   // 0x00000001405AB790
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);         // 0x00000001405394F0

// Posts the event to the notifier, then calls every registered listener with the owner and the event.
// 0x00000001406210E0
void sub_00000001406210E0(Owner_1406210E0* pOwner, int nEvent)
{
    Notifier_140554A70* pNotifier = sub_00000001405AB790();
    sub_00000001405394F0(pNotifier, nEvent);
    for (Listener_1406210E0& tListener : pNotifier->tListeners)
        tListener.pfnCallback(tListener.pContext, pOwner, nEvent);
}
