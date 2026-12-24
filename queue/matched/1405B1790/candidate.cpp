// 0x00000001405B1790  lane 2r-djd1
// Looks up this object's notifier, applies the change to it, then tells every registered listener about it.

struct Listener_1404E61C0
{
    void (*pfnNotify)(void* pContext, void* pSource, int nValue);
    void* pContext;
};

struct Notifier_1404E61C0
{
    char aUnk00[0x38];
    Listener_1404E61C0* pListenersBegin;   // 0x38
    Listener_1404E61C0* pListenersEnd;     // 0x40
};

Notifier_1404E61C0* Assure(void* pSource);   // 0x000000014053CE60
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x00000001405B1790
void sub_00000001405B1790(void* pSource, int nValue)
{
    Notifier_1404E61C0* pNotifier = Assure(pSource);
    sub_00000001404CAC50(pNotifier, nValue);
    Listener_1404E61C0* pEnd = pNotifier->pListenersEnd;
    for (Listener_1404E61C0* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
