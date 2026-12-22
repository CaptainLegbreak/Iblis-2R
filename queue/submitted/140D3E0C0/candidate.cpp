unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct InputData_140D3E0C0
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
    char aUnk14[0x15 - 0x14];
    bool bKeyRepeat;                        // 0x15
    char aUnk16[0x1A - 0x16];
    bool bActionRepeat;                     // 0x1A
};
struct Message_140D3E0C0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140D3E0C0* pData;             // 0x10
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Modal_140D3E0C0
{
    char aUnk000[0x210];
    bool bConfirmHeld;                      // 0x210

};
struct Panel_140CB2170;
struct Event_140CB2170;
void sub_0000000140692AC0(Panel_140CB2170* pPanel, Event_140CB2170* pEvent);   // 0x0000000140692AC0

// non-original: the parameter as a one-member struct passed by value, which gives the original's home slots
struct Param0_140D3E0C0 { Modal_140D3E0C0* value; };
// Modal input: a modal confirm message is swallowed; Enter (classic UI) or the first controller button (new UI)
// holds the confirm while pressed and releases it on key up / action end, marking the input handled. Anything else
// goes to the base handler.
// 0x0000000140D3E0C0
void sub_0000000140D3E0C0(Param0_140D3E0C0 pThis_p, Message_140D3E0C0* pMessage)
{
    Modal_140D3E0C0* pThis = pThis_p.value;
    if (pMessage->nTarget == sub_00000001400649B0("odalMessage", 0xaf64004c860229b8ull)
        && pMessage->nAction == sub_00000001400649B0("onfirm", 0xaf63fe4c86022652ull))
        return;
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        InputData_140D3E0C0* pData = pMessage->pData;
        unsigned long long nAction = pMessage->nAction;
        if (!g_0000000141EBE4B7)
        {
            switch (nAction)
            {
            case 0x0c6c9a21286af9d8ull:
                if (pData->nCode != 13)
                    break;
                if (!pData->bKeyRepeat)
                    pThis->bConfirmHeld = true;
                goto Handled;
            case 0x8bb70afde97bd9b1ull:
                if (pData->nCode != 13)
                    break;
                pThis->bConfirmHeld = false;
                goto Handled;
            }
        }
        else
        {
            switch (nAction)
            {
            case 0x1e439768f7dd4594ull:
                if (pData->nCode != 0)
                    break;
                if (!pData->bActionRepeat)
                    pThis->bConfirmHeld = true;
                goto Handled;
            case 0x4d833cc71f08b3c0ull:
                if (pData->nCode != 0)
                    break;
                pThis->bConfirmHeld = false;
                goto Handled;
            }
        }
    }
    sub_0000000140692AC0((Panel_140CB2170*)pThis, (Event_140CB2170*)pMessage);
    return;
Handled:
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
}
