// Ported by tools/clone_port.py from the verified 0x00000001405009E0 (sub_00000001405009E0): the same code once relocations are masked.
// 0x00000001405009E0  lane 2r-djd1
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

Notifier_1404E61C0* Assure(void* pSource);   // 0x00000001406960B0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_00000001404CAC50(Notifier_1404E61C0* pNotifier, int nValue);   // 0x00000001404CAC50

// 0x0000000140827510
void sub_0000000140827510(void* pSource, int nValue)
{
    Notifier_1404E61C0* pNotifier = Assure(pSource);
    sub_00000001404CAC50(pNotifier, nValue);
    Listener_1404E61C0* pEnd = pNotifier->pListenersEnd;
    for (Listener_1404E61C0* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
