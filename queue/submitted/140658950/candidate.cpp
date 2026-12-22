unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
bool sub_00000001400A03E0(int nId);   // 0x00000001400A03E0
struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* p, float ratio, bool manual);   // 0x0000000140688CF0

struct Message_140658950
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
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct ChatPanel_140658950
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

    void OnEvent(Message_140658950* pMessage);
    void OnChatEvent(Message_140658950* pMessage);   // 0x0000000140658A80
    bool OnRightClick();                    // 0x00000001406590D0
    void OnEventBase(Message_140658950* pMessage);   // 0x00000001406AFBA0
    // iblis: differs called with the panel and the message like the other base handlers
};

// Chat panel events: a right click (when allowed) is handled by 0x1406590D0; a channel change refreshes the panel and
// scrolls it to the end; chat events go to 0x140658A80; the rest to the base handler.
// 0x0000000140658950
void ChatPanel_140658950::OnEvent(Message_140658950* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0x4ae067c6248b6042ull:
        if (pMessage->nAction == sub_00000001400649B0("ightMouseButtonDown", 0xaf640f4c86024335ull)
            && (!g_0000000141EF6910 || g_0000000141EF6910->bD8 || sub_00000001400A03E0(5))
            && OnRightClick())
        {
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
        break;
    case 0xcf60ce3532d6c62aull:
        if (pMessage->nAction == sub_00000001400649B0("hannelChanged", 0xaf63fe4c86022652ull) && nMode == 0)
        {
            Refresh();
            if (pScroll)
                sub_0000000140688CF0(pScroll, 1.0f, true);
        }
        break;
    case 0xffb7c0494a4f335aull:
        OnChatEvent(pMessage);
        return;
    }
    OnEventBase(pMessage);
}
