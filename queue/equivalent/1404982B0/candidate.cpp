unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Payload_1404982B0
{
    char pad0[0x10];
    int nRepeat;                            // 0x10
};
struct Message_1404982B0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_1404982B0* pPayload;            // 0x10
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
struct Game_140683CB0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void OnMessage(Message_1404982B0* pMessage);   // 0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern Game_140683CB0* g_0000000141E07B00;  // 0x0000000141E07B00
bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0
void sub_00000001406154F0(Game_140683CB0* pListener);   // 0x00000001406154F0

struct Screen_1404982B0
{
    char pad0[0x1B4];
    int nTips;                              // 0x1B4

    void sub_0000000140498590();   // 0x0000000140498590
    void sub_0000000140605CA0(Message_1404982B0* pMessage);   // 0x0000000140605CA0
    void sub_00000001404982B0(Message_1404982B0* pMessage);
};

// A fresh controller action or a text tooltip opens the next tip; anything else goes to the base handler.
// 0x00000001404982B0
void Screen_1404982B0::sub_00000001404982B0(Message_1404982B0* pMessage)
{
    Payload_1404982B0* pPayload = pMessage->pPayload;
    if ((pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
            && pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull)
            && !pPayload->nRepeat)
        || (pMessage->nTarget == sub_000000014005FAB0("utorialTip", 0xaf64094c86023903ull)
            && pMessage->nAction == sub_000000014005FAB0("extTooltip", 0xaf64034c86022ed1ull))) {
        ++nTips;
        sub_0000000140498590();
        if (g_0000000141E076A8)
            g_0000000141E076A8->pending = true;
        return;
    }
    sub_0000000140605CA0(pMessage);
}
