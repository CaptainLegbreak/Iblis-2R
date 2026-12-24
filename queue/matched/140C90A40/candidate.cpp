unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Buffer_1405E7EA0;
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Widget;
struct WidgetEvent140CD10F0;
void sub_0000000140605CA0(Widget* panel, WidgetEvent140CD10F0* event);   // 0x0000000140605CA0

// Dispatches the message through the UI manager and frees its data.
inline void Send_140C90A40(Message* pMessage)
{
    if (g_0000000141E076A8)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct InputData_140C90A40
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Event_140C90A40
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140C90A40* pData;             // 0x10
};
struct UIState_140C90A40
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
};

// Button binding modal input: controller buttons 9 and 10 close the modal; every controller action is consumed while
// it is open. Other events go to the base handler.
// 0x0000000140C90A40
void sub_0000000140C90A40(Widget* pThis, Event_140C90A40* pEvent)
{
    if (pEvent->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && pEvent->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        if ((unsigned)(pEvent->pData->nCode - 9) <= 1)
        {
            auto action = sub_000000014005FAB0("losePanel", 0xaf63fe4c86022652ull);
            auto target = sub_000000014005FAB0("anelManager", 0xaf640d4c86023fcfull);
            Message m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&m), "ButtonBindingModal", 0x13);
            m.flag = true;
            Send_140C90A40(&m);
        }
        UIState_140C90A40* pUI = (UIState_140C90A40*)g_0000000141E076A8;
        if (pUI)
            pUI->pending = true;
        return;
    }
    sub_0000000140605CA0(pThis, (WidgetEvent140CD10F0*)pEvent);
}
