unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct Payload_140CD1A90
{
    int nKey;                               // 0x00
};
struct Message_140CD1A90
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_140CD1A90* pPayload;            // 0x10
};

struct View_140CD1A90
{
    void sub_0000000140CD1B70(bool bDown);   // 0x0000000140CD1B70
    void sub_000000014066D900(Message_140CD1A90* pMessage);   // 0x000000014066D900
    void sub_0000000140673A30(Message_140CD1A90* pMessage);   // 0x0000000140673A30
    void sub_0000000140CD1A90(Message_140CD1A90* pMessage);
};

// Key 0x23 binding presses go to 0x140CD1B70; then the message goes on to one of two base handlers.
// 0x0000000140CD1A90
void View_140CD1A90::sub_0000000140CD1A90(Message_140CD1A90* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)) {
        unsigned long long nDown = sub_00000001400649B0("indingDown", 0xaf63ff4c86022805ull);
        if ((pMessage->nAction == nDown || pMessage->nAction == sub_00000001400649B0("indingUp", 0xaf63ff4c86022805ull))
            && pMessage->pPayload->nKey == 0x23)
            sub_0000000140CD1B70(pMessage->nAction == nDown);
    }
    if (pMessage->nTarget == 0x4ae067c6248b6042ull)
        sub_000000014066D900(pMessage);
    else
        sub_0000000140673A30(pMessage);
}
