// Applies a change to the object, then tells every registered listener about it.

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

void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x0000000140554A70
void sub_0000000140554A70(Notifier_140554A70* pNotifier, void* pSource, int nValue)
{
    sub_00000001405394F0(pNotifier, nValue);
    Listener_140554A70* pEnd = pNotifier->pListenersEnd;
    for (Listener_140554A70* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
