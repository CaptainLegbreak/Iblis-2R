unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Widget;
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
void sub_00000001400789F0();   // 0x00000001400789F0

struct InputData_140CB6670
{
    char aUnk00[0x10];
    int nCode;                              // 0x10
    char aUnk14[0x15 - 0x14];
    bool bKeyRepeat;                        // 0x15
    char aUnk16[0x1A - 0x16];
    bool bActionRepeat;                     // 0x1A
};
struct Message_140CB6670
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
    InputData_140CB6670* pData;             // 0x10
};
struct UI
{
    char aUnk00[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

// Front-end panel handler: "go to main menu" navigation, or the first controller action / Escape key while no input
// is pending, returns to the main menu (the input is then marked handled). Every message also goes to the base handler.
// 0x0000000140CB6670
void sub_0000000140CB6670(Widget* pThis, Message_140CB6670* pMessage)
{
    unsigned long long nFrontEnd = sub_00000001400649B0("rontEndNavigation", 0xaf63fb4c86022139ull);
    unsigned long long nTarget = pMessage->nTarget;
    if (nTarget == nFrontEnd)
    {
        if (pMessage->nAction == sub_00000001400649B0("oMainMenu", 0xaf64094c86023903ull))
            sub_00000001400789F0();
    }
    else if (nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull)
        && (!g_0000000141EF6910 || !g_0000000141EF6910->pending))
    {
        InputData_140CB6670* pData = pMessage->pData;
        bool bBack = false;
        if (pMessage->nAction == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
            bBack = !pData->bActionRepeat && pData->nCode == 0;
        else if (pMessage->nAction == sub_00000001400649B0("eyDown", 0xaf64064c860233eaull))
            bBack = !pData->bKeyRepeat && pData->nCode == 27;
        if (bBack)
        {
            sub_00000001400789F0();
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
        }
    }
    sub_00000001406678E0(pThis, pMessage);
}
