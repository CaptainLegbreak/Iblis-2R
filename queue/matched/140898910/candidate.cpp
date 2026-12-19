// Ported by tools/clone_port.py from the verified 0x000000014056F370 (sub_000000014056F370): the same code once relocations are masked.
// 0x000000014056F370  lane 2r-djd1
// Looks up this object's notifier, applies the change to it, then tells every registered listener about it.

struct Listener_140554A70
{
    void (*pfnNotify)(void* pContext, void* pSource, int nValue);
    void* pContext;
};

struct Notifier_140554A70
{
    char aUnk00[0x38];
    Listener_140554A70* pListenersBegin;   // 0x38
    Listener_140554A70* pListenersEnd;     // 0x40
};

Notifier_140554A70* sub_0000000140705D00(void* pSource);   // 0x0000000140705D00
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x0000000140898910
void sub_0000000140898910(void* pSource, int nValue)
{
    Notifier_140554A70* pNotifier = sub_0000000140705D00(pSource);
    sub_00000001405394F0(pNotifier, nValue);
    Listener_140554A70* pEnd = pNotifier->pListenersEnd;
    for (Listener_140554A70* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
