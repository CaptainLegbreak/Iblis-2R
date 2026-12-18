// DebugPanel.cpp: toggles the panel's open flag (+0x00). On opening, unless 0x140298800 says the state at +0x20 is
// already set up, sets it up for the client's data set (passed on; sets 1-3: 0x140297030, others: 0x140298810); when the
// panel ends up closed, calls 0x14029CD40.

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

struct sub_00000001401D4DF0_Panel
{
    bool bOpen;                                        // +0x00
    char _unk0x01[0x1F];
    unsigned char tState;                              // +0x20
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
unsigned char sub_0000000140298800(const unsigned char* pValue);   // 0x0000000140298800
void sub_0000000140297030(unsigned char* pState, unsigned char nDataFlag);   // 0x0000000140297030
void sub_0000000140298810(unsigned char* pState, unsigned char nDataFlag);   // 0x0000000140298810
void sub_000000014029CD40();   // 0x000000014029CD40

// 0x00000001401D4DF0
void sub_00000001401D4DF0(sub_00000001401D4DF0_Panel* pPanel)
{
    const bool bWasOpen = pPanel->bOpen;
    pPanel->bOpen = !bWasOpen;
    if (!bWasOpen && !sub_0000000140298800(&pPanel->tState))
    {
        const unsigned char nDataFlag = sub_0000000140076010_GetClientGlobals()->nDataFlag;
        if ((unsigned char)(nDataFlag - 1) <= 2)
        {
            sub_0000000140297030(&pPanel->tState, nDataFlag);
        }
        else
        {
            sub_0000000140298810(&pPanel->tState, nDataFlag);
        }
    }

    if (!pPanel->bOpen)
    {
        sub_000000014029CD40();
    }
}
