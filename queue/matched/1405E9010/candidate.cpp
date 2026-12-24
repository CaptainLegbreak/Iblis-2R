unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
extern bool g_0000000141DDF000[];   // 0x0000000141DDF000
inline bool IsFeatureEnabled(int nId) { return g_0000000141DDF000[nId]; }
struct Owner_688CF0;
void sub_0000000140619300(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140619300

struct Message_1405E9010
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
    char aUnkB9[0xD8 - 0xB9];
    bool bD8;                               // 0xD8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct ChatPanel_1405E9010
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
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Refresh();                 // 0xB8

    char aUnk008[0xC0 - 0x08];
    Owner_688CF0* pScroll;                  // 0xC0
    char aUnkC8[0x200 - 0xC8];
    int nMode;                              // 0x200

    void OnEvent(Message_1405E9010* pMessage);
    void OnChatEvent(Message_1405E9010* pMessage);   // 0x00000001405E9130
    bool OnRightClick();                    // 0x00000001405E9780
    void OnEventBase(Message_1405E9010* pMessage);   // 0x00000001406403E0
    // iblis: differs called with the panel and the message like the other base handlers
};

// Chat panel events: a right click (when allowed) is handled by 0x1405E9780; a channel change refreshes the panel and
// scrolls it to the end; chat events go to 0x1405E9130; the rest to the base handler.
// 0x00000001405E9010
void ChatPanel_1405E9010::OnEvent(Message_1405E9010* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0x4ae067c6248b6042ull:
        if (pMessage->nAction == sub_000000014005FAB0("ightMouseButtonDown", 0xaf640f4c86024335ull)
            && (!g_0000000141E076A8 || g_0000000141E076A8->bD8 || IsFeatureEnabled(5))
            && OnRightClick())
        {
            if (g_0000000141E076A8)
                g_0000000141E076A8->pending = true;
            return;
        }
        break;
    case 0xcf60ce3532d6c62aull:
        if (pMessage->nAction == sub_000000014005FAB0("hannelChanged", 0xaf63fe4c86022652ull) && nMode == 0)
        {
            Refresh();
            if (pScroll)
                sub_0000000140619300(pScroll, 1.0f, true);
        }
        break;
    case 0xffb7c0494a4f335aull:
        OnChatEvent(pMessage);
        return;
    }
    OnEventBase(pMessage);
}
