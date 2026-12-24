// Applies a change to the object, then tells every registered listener about it.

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

void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x00000001404E61C0
void sub_00000001404E61C0(Notifier_1404E61C0* pNotifier, void* pSource, int nValue)
{
    sub_00000001404CAC50(pNotifier, nValue);
    Listener_1404E61C0* pEnd = pNotifier->pListenersEnd;
    for (Listener_1404E61C0* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
