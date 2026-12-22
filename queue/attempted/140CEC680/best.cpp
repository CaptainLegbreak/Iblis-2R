unsigned long long sub_00000001400649B0(const char*, unsigned long long);   // 0x00000001400649B0

struct UI
{
    char unk00[0xB8];
    bool pending;                   // 0xB8
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910

struct Input_140CEC8A0 { void* unknown; const char* text; };
void sub_0000000140CEC8A0(Input_140CEC8A0* p);   // 0x0000000140CEC8A0

struct Action_140CEC680
{
    char pad00[0x10];
    int nAction;                    // 0x10
};

struct Event_140CEC680
{
    unsigned long long manager;     // 0x00
    unsigned long long event;       // 0x08
    void* data;                     // 0x10
};
void sub_0000000140675550(Input_140CEC8A0* p, Event_140CEC680* pEvent);   // 0x0000000140675550

// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140CEC680(const char* name)
{
    return sub_00000001400649B0(name + 1, (0xcbf29ce484222325ull ^ (unsigned char)*name) * 0x100000001b3ull);
}

// Closes the dialog on a modal dismiss, on controller action 23 or on an input-method change (the first two also
// mark the UI pending); any other event goes to the default handler.
// 0x0000000140CEC680
void sub_0000000140CEC680(Input_140CEC8A0* p, Event_140CEC680* pEvent)
{
    bool bClose = false;
    if (pEvent->manager == HashName_140CEC680("ModalMessage") && pEvent->event == HashName_140CEC680("Dismiss"))
        bClose = true;
    if (pEvent->manager == HashName_140CEC680("InputMessage"))
    {
        Action_140CEC680* pAction = (Action_140CEC680*)pEvent->data;
        if (pEvent->event == HashName_140CEC680("ControllerActionBegin") && pAction->nAction == 0x17)
            bClose = true;
    }
    if (pEvent->manager == HashName_140CEC680("SystemMessage") && pEvent->event == HashName_140CEC680("InputMethodChanged"))
    {
        sub_0000000140CEC8A0(p);
        return;
    }
    if (!bClose)
    {
        sub_0000000140675550(p, pEvent);
        return;
    }
    if (g_0000000141EF6910)
        g_0000000141EF6910->pending = true;
    sub_0000000140CEC8A0(p);
}
