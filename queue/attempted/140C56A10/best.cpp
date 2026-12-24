unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

struct Payload_140C56A10
{
    int nKey;                               // 0x00
};
struct Message_140C56A10
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    Payload_140C56A10* pPayload;            // 0x10
};

struct View_140C56A10
{
    void sub_0000000140C56AF0(bool bDown);   // 0x0000000140C56AF0
    void sub_00000001405FDFC0(Message_140C56A10* pMessage);   // 0x00000001405FDFC0
    void sub_0000000140604180(Message_140C56A10* pMessage);   // 0x0000000140604180
    void sub_0000000140C56A10(Message_140C56A10* pMessage);
};

// Key 0x23 binding presses go to 0x140C56AF0; then the message goes on to one of two base handlers.
// 0x0000000140C56A10
void View_140C56A10::sub_0000000140C56A10(Message_140C56A10* pMessage)
{
    if (pMessage->nTarget == sub_000000014005FAB0("nputMessage", 0xaf64044c86023084ull)) {
        unsigned long long nDown = sub_000000014005FAB0("indingDown", 0xaf63ff4c86022805ull);
        if ((pMessage->nAction == nDown || pMessage->nAction == sub_000000014005FAB0("indingUp", 0xaf63ff4c86022805ull))
            && pMessage->pPayload->nKey == 0x23)
            sub_0000000140C56AF0(pMessage->nAction == nDown);
    }
    if (pMessage->nTarget == 0x4ae067c6248b6042ull)
        sub_00000001405FDFC0(pMessage);
    else
        sub_0000000140604180(pMessage);
}
