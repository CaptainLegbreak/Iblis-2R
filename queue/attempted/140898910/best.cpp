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

char* sub_0000000140705D00();   // 0x0000000140705D00
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// Inlined copy of 0x140554A70: apply the change, then tell every registered listener about it.
inline void Notify_140898910(Notifier_140554A70* pNotifier, void* pSource, int nValue)
{
    sub_00000001405394F0(pNotifier, nValue);
    Listener_140554A70* pEnd = pNotifier->pListenersEnd;
    for (Listener_140554A70* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}

// Sends a change to the notifier that 0x140705D00 returns.
// 0x0000000140898910
void sub_0000000140898910(void* pSource, int nValue)
{
    Notify_140898910((Notifier_140554A70*)sub_0000000140705D00(), pSource, nValue);
}
