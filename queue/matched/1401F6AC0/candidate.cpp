unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Action_1401F6AC0
{
    char pad0x00[0x10];
    int nButton;                            // 0x10
};
struct Message_1401F6AC0
{
    unsigned long long target;              // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct Panel_1401F6AC0;
struct Focus_1401F6AC0
{
    char pad0x00[0x190];
    Panel_1401F6AC0* pFocused;              // 0x190
};
struct UI
{
    void** table;
    char pad[0xB0];
    bool pending;                             // 0xB8
    char pad0xB9[0x17];
    Focus_1401F6AC0* group;                // 0xD0
};
// non-original: volatile keeps the message's stores ahead of the read of the UI's table, as the original has them.
__forceinline void Fill(volatile Message_1401F6AC0* m, unsigned long long target, unsigned long long action)
{
    m->action = action;
    m->data = nullptr;
    m->flag = true;
    m->target = target;
}
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
void sub_00000001401F3160(Panel_1401F6AC0* pPanel, Message_1401F6AC0* pMessage);   // 0x00000001401F3160

// Turns the confirm button of a controller into the imbue panel's Confirm message; other messages go to the base panel.
// 0x00000001401F6AC0
void sub_00000001401F6AC0(Panel_1401F6AC0* pThis, Message_1401F6AC0* pMessage)
{
    if (g_0000000141EBE4B7 && pMessage->target == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        UI* pUI = g_0000000141EF6910;
        if (!pUI || !pUI->pending)
        {
            Action_1401F6AC0* pAction = (Action_1401F6AC0*)pMessage->data;
            if (pUI->group->pFocused == pThis
                && pMessage->action == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
                && pAction->nButton == 2)
            {
                auto target = sub_00000001400649B0("mbueItemPanelMessage", 0xaf64044c86023084ull);
                auto action = sub_00000001400649B0("onfirm", 0xaf63fe4c86022652ull);
                Message_1401F6AC0 m;
                Fill(&m, target, action);
                using Dispatch = void (*)(UI*, Message_1401F6AC0*);
                reinterpret_cast<Dispatch>((*(void** volatile*)&pUI->table)[4])(pUI, &m);
                if (m.data)
                {
                    using Free = void (*)(void*, void*);
                    auto a = reinterpret_cast<void***>((char*)&g_0000000141A87F18);
                    reinterpret_cast<Free>((*a)[4])(a, m.data);
                }
                if (g_0000000141EF6910)
                    g_0000000141EF6910->pending = true;
                return;
            }
        }
    }
    sub_00000001401F3160(pThis, pMessage);
}
