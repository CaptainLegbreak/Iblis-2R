// 0x00000001406210E0  lane 2r-djd1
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

Notifier_140554A70* sub_00000001401B2F60(void* pSource);   // 0x00000001405AB790
void sub_00000001405394F0(Notifier_140554A70* pNotifier, int nValue);   // 0x00000001405394F0

// 0x00000001406210E0
void sub_00000001406210E0(void* pSource, int nValue)
{
    Notifier_140554A70* pNotifier = sub_00000001401B2F60(pSource);
    sub_00000001405394F0(pNotifier, nValue);
    Listener_140554A70* pEnd = pNotifier->pListenersEnd;
    for (Listener_140554A70* pListener = pNotifier->pListenersBegin; pListener != pEnd; ++pListener)
        pListener->pfnNotify(pListener->pContext, pSource, nValue);
}
