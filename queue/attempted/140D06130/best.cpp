unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
struct Widget;
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0

struct Setting_00000001400A4060;
struct sub_0000000140823E40_Pipe;
Setting_00000001400A4060* sub_0000000140170630();   // 0x0000000140170630
int sub_0000000140823E40(sub_0000000140823E40_Pipe* pPipe);   // 0x0000000140823E40
// iblis: differs the caller here tests eax after the call, so it returns a value
extern int g_0000000141EDB0E4;   // 0x0000000141EDB0E4

struct Message_140D06130
{
    unsigned long long nTarget;             // 0x00
    unsigned long long nAction;             // 0x08
};

struct DialogText_140D06130
{
    char aUnk000[0x17C];
    bool bClicked;                          // 0x17C

    void OnMessage(Message_140D06130* pMessage);
    void FinishScrolling();                 // 0x0000000140D06280
};

// Scrolling dialog text: the end of the scroll finishes it; a mouse button marks it clicked (after the base handler);
// a manual scroll input is swallowed while manual scrolling is on and the setting refuses it.
// 0x0000000140D06130
void DialogText_140D06130::OnMessage(Message_140D06130* pMessage)
{
    if (pMessage->nTarget == sub_00000001400649B0("ialogMessage", 0xaf63f94c86021dd3ull)
        && pMessage->nAction == sub_00000001400649B0("crollingTextEnd", 0xaf640e4c86024182ull))
    {
        FinishScrolling();
        return;
    }
    if (pMessage->nTarget == sub_00000001400649B0("nputMessage", 0xaf64044c86023084ull))
    {
        sub_00000001406678E0((Widget*)this, pMessage);
        unsigned long long nLeft = sub_00000001400649B0("eftMouseButtonDown", 0xaf64014c86022b6bull);
        unsigned long long nAction = pMessage->nAction;
        if (nAction == nLeft || nAction == sub_00000001400649B0("ightMouseButtonDown", 0xaf640f4c86024335ull))
            bClicked = true;
        return;
    }
    if (pMessage->nTarget == sub_00000001400649B0("crollController", 0xaf640e4c86024182ull)
        && pMessage->nAction == sub_00000001400649B0("anualScrollInput", 0xaf64004c860229b8ull)
        && g_0000000141EDB0E4
        && !sub_0000000140823E40((sub_0000000140823E40_Pipe*)sub_0000000140170630()))
        return;
    sub_00000001406678E0((Widget*)this, pMessage);
}
