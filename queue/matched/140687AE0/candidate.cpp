unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Payload_140687AE0
{
    char pad0[0x10];
    int nRepeat;                            // 0x10
};
struct Message_140687AE0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_140687AE0* pPayload;            // 0x10
};
struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
struct Game_140683CB0
{
    virtual void vf00(); virtual void vf08(); virtual void vf10(); virtual void vf18();
    virtual void OnMessage(Message_140687AE0* pMessage);   // 0x20
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern Game_140683CB0* g_0000000141EF6968;  // 0x0000000141EF6968
bool sub_00000001400BD230(bool bFlag);   // 0x00000001400BD230
void sub_0000000140684ED0(Game_140683CB0* pListener);   // 0x0000000140684ED0

struct Screen_140687AE0
{
    void sub_0000000140675550(Message_140687AE0* pMessage);   // 0x0000000140675550
    void sub_0000000140687AE0(Message_140687AE0* pMessage);
};

// Input messages go to the active listener first; a fresh controller action opens the overlay instead.
// 0x0000000140687AE0
void Screen_140687AE0::sub_0000000140687AE0(Message_140687AE0* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && (!g_0000000141EF6910 || !g_0000000141EF6910->pending)) {
        Game_140683CB0* pListener = g_0000000141EF6968;
        if (pListener) {
            Payload_140687AE0* pPayload = pMessage->pPayload;
            if (pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull) && !pPayload->nRepeat) {
                if (sub_00000001400BD230(false)) {
                    sub_0000000140684ED0(g_0000000141EF6968);
                    if (g_0000000141EF6910)
                        g_0000000141EF6910->pending = true;
                    return;
                }
            } else {
                pListener->OnMessage(pMessage);
            }
        }
    }
    sub_0000000140675550(pMessage);
}
