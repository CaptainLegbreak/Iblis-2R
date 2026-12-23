unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
struct Buffer_1406577E0;
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Widget;
struct WidgetEvent140D55350;
void sub_0000000140675550(Widget* panel, WidgetEvent140D55350* event);   // 0x0000000140675550

// Dispatches the message through the UI manager and frees its data.
inline void Send_140D134B0(Message* pMessage)
{
    if (g_0000000141EF6910)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141EF6910->table[4])(g_0000000141EF6910, pMessage);
    }
    if (pMessage->data)
    {
        using Free = void (*)(void*, void*);
        auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
        reinterpret_cast<Free>((*a)[4])(a, pMessage->data);
    }
}

struct InputData_140D134B0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
};
struct Event_140D134B0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140D134B0* pData;             // 0x10
};
struct UIState_140D134B0
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
};

// Button binding modal input: controller buttons 9 and 10 close the modal; every controller action is consumed while
// it is open. Other events go to the base handler.
// 0x0000000140D134B0
void sub_0000000140D134B0(Widget* pThis, Event_140D134B0* pEvent)
{
    if (pEvent->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && pEvent->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
    {
        if ((unsigned)(pEvent->pData->nCode - 9) <= 1)
        {
            auto action = sub_00000001400649B0("losePanel", 0xaf63fe4c86022652ull);
            auto target = sub_00000001400649B0("anelManager", 0xaf640d4c86023fcfull);
            Message m;
            m.data = nullptr;
            m.flag = true;
            m.target = target;
            m.action = action;
            sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&m), "ButtonBindingModal", 0x13);
            m.flag = true;
            Send_140D134B0(&m);
        }
        UIState_140D134B0* pUI = (UIState_140D134B0*)g_0000000141EF6910;
        if (pUI)
            pUI->pending = true;
        return;
    }
    sub_0000000140675550(pThis, (WidgetEvent140D55350*)pEvent);
}
