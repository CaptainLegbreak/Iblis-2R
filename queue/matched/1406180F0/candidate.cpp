unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Payload_1406180F0
{
    char pad0[0x10];
    int nRepeat;                            // 0x10
};
struct Message_1406180F0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_1406180F0* pPayload;            // 0x10
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
struct Game_140683CB0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void OnMessage(Message_1406180F0* pMessage);   // 0x20
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern Game_140683CB0* g_0000000141E07B00;  // 0x0000000141E07B00
bool sub_00000001400A62C0(bool bFlag);   // 0x00000001400A62C0
void sub_00000001406154F0(Game_140683CB0* pListener);   // 0x00000001406154F0

struct Screen_1406180F0
{
    void sub_0000000140605CA0(Message_1406180F0* pMessage);   // 0x0000000140605CA0
    void sub_00000001406180F0(Message_1406180F0* pMessage);
};

// Input messages go to the active listener first; a fresh controller action opens the overlay instead.
// 0x00000001406180F0
void Screen_1406180F0::sub_00000001406180F0(Message_1406180F0* pMessage)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)
        && (!g_0000000141E076A8 || !g_0000000141E076A8->pending)) {
        Game_140683CB0* pListener = g_0000000141E07B00;
        if (pListener) {
            Payload_1406180F0* pPayload = pMessage->pPayload;
            if (pMessage->nAction == sub_000000014005FAB0("ontrollerActionBegin", 0xaf63fe4c86022652ull) && !pPayload->nRepeat) {
                if (sub_00000001400A62C0(false)) {
                    sub_00000001406154F0(g_0000000141E07B00);
                    if (g_0000000141E076A8)
                        g_0000000141E076A8->pending = true;
                    return;
                }
            } else {
                pListener->OnMessage(pMessage);
            }
        }
    }
    sub_0000000140605CA0(pMessage);
}
