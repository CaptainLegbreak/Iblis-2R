unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

struct UI
{
    char pad0[0xB8];
    bool pending;                           // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct InputData_140CFF4D0
{
    char pad00[0x10];
    int nButton;                            // 0x10
};
struct Message_140CFF4D0
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nEvent;              // 0x08
    InputData_140CFF4D0* pData;             // 0x10
};

struct BindingsPanel_140CFF4D0
{
    virtual void Vf0(); virtual void Vf1(); virtual void Vf2(); virtual void Vf3();
    virtual void Vf4(); virtual void Vf5(); virtual void Vf6(); virtual void Vf7();
    virtual void Vf8(); virtual void Vf9(); virtual void Vf10(); virtual void Vf11();
    virtual void Vf12(); virtual void Vf13(); virtual void Vf14(); virtual void Vf15();
    virtual void Vf16(); virtual void Vf17();
    virtual void Accept();                  // 0x90
    virtual void Back();                    // 0x98
    char pad08[0x1E0 - 0x08];
    bool bBusy;                             // 0x1E0
};

void sub_0000000140D0FFB0(BindingsPanel_140CFF4D0* pPanel, Message_140CFF4D0* pMessage);   // 0x0000000140D0FFB0
// iblis: differs this caller passes the panel and the message on to the base handler

// The options bindings panel's message handler: its own accept/back messages, controller buttons (back on button 0,
// accept on 23 or 9 when idle, bumpers and triggers taken) and a change of input method; the rest goes to the base.
// 0x0000000140CFF4D0
void sub_0000000140CFF4D0(BindingsPanel_140CFF4D0* pPanel, Message_140CFF4D0* pMessage)
{
    switch (pMessage->nTarget)
    {
    case 0xf16c2c88d68e5e3eull:
        switch (pMessage->nEvent)
        {
        case 0xeef6d9f7bb1d32afull:
            pPanel->Back();
            return;
        case 0x5e8250fb85d64c23ull:
            pPanel->Accept();
            return;
        }
        return;
    case 0x4ae067c6248b6042ull:
    {
        InputData_140CFF4D0* pData = pMessage->pData;
        if ((!g_0000000141EF6910 || !g_0000000141EF6910->pending)
            && pMessage->nEvent == sub_00000001400649B0("ontrollerActionBegin", 0xaf63fe4c86022652ull))
        {
            int nButton = pData->nButton;
            if (nButton == 0)
                pPanel->Back();
            else if (!pPanel->bBusy && (nButton == 0x17 || nButton == 9))
                pPanel->Accept();
            else if (!((unsigned)(nButton - 7) <= 1 || (unsigned)(nButton - 0x13) <= 1))
            {
                sub_0000000140D0FFB0(pPanel, pMessage);
                return;
            }
            if (g_0000000141EF6910)
                g_0000000141EF6910->pending = true;
            return;
        }
        sub_0000000140D0FFB0(pPanel, pMessage);
        return;
    }
    case 0x0de12ed29786f15bull:
        if (pMessage->nEvent == sub_00000001400649B0("nputMethodChanged", 0xaf64044c86023084ull) && !pPanel->bBusy)
            pPanel->Accept();
        break;
    }
    sub_0000000140D0FFB0(pPanel, pMessage);
}
