// 0x0000000140C7F330  unless the dialogue is in state 2: when the quest log is enabled, runs the object's virtual at
// +0x98 and posts a QuestLogPanelMessage to PlayDialogue through the UI; then re-posts the object's own pending
// message (at +0x558) when it has both a target and an action. Message shape from the verified 0x14006EBD0.
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
struct Message{unsigned long long target,action;void*data;bool flag;};
struct UI{void**table;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
extern char g_0000000141DCF25F; // 0x0000000141DCF25F

#pragma pack(push, 4)
struct Dialogue_140C7F330
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Begin(unsigned long long nId);   // +0x98

    char pad008[0x544 - 0x08];
    unsigned long long nId;                 // 0x544
    char pad54C[0x558 - 0x54C];
    unsigned long long nPendingTarget;      // 0x558
    unsigned long long nPendingAction;      // 0x560
    char pad568[0xAAC - 0x568];
    int nState;                             // 0xAAC

    void sub_0000000140C7F330();
};
#pragma pack(pop)

// 0x0000000140C7F330
void Dialogue_140C7F330::sub_0000000140C7F330()
{
    if (nState == 2)
        return;
    Message m;
    if (g_0000000141DCF25F)
    {
        Begin(nId);
        auto target = sub_000000014005FAB0("uestLogPanelMessage", 0xaf640c4c86023e1cull);
        auto action = sub_000000014005FAB0("layDialogue", 0xaf640d4c86023fcfull);
        m.target = target;
        m.data = nullptr;
        m.flag = true;
        m.action = action;
        if (g_0000000141E076A8)
        {
            using Dispatch = void(*)(UI*, Message*);
            reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, &m);
        }
        if (m.data)
        {
            using Free = void(*)(void*, void*);
            auto a = reinterpret_cast<void***>((char*)&g_0000000141998D18);
            reinterpret_cast<Free>((*a)[4])(a, m.data);
        }
    }
    Message* pPending = reinterpret_cast<Message*>(&nPendingTarget);
    if (pPending->target && nPendingAction && g_0000000141E076A8)
    {
        using Dispatch = void(*)(UI*, Message*);
        reinterpret_cast<Dispatch>(g_0000000141E076A8->table[4])(g_0000000141E076A8, pPending);
    }
}
