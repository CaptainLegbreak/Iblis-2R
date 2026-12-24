unsigned long long sub_000000014005FAB0(const char*, unsigned long long);   // 0x000000014005FAB0

struct UI
{
    char unk00[0xB8];
    bool pending;                   // 0xB8
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8

struct Input_140C6BD90 { void* unknown; const char* text; };
void sub_0000000140C6BD90(Input_140C6BD90* p);   // 0x0000000140C6BD90

struct Action_140C6BB70
{
    char pad00[0x10];
    int nAction;                    // 0x10
};

struct Event_140C6BB70
{
    unsigned long long manager;     // 0x00
    unsigned long long event;       // 0x08
    void* data;                     // 0x10
};
void sub_0000000140605CA0(Input_140C6BD90* p, Event_140C6BB70* pEvent);   // 0x0000000140605CA0

// Non-original hash prefix helper: the observed seeds equal FNV-1a of the first name character.
inline unsigned long long HashName_140C6BB70(const char* name)
{
    return sub_000000014005FAB0(name + 1, (0xcbf29ce484222325ull ^ (unsigned char)*name) * 0x100000001b3ull);
}

// Closes the dialog on a modal dismiss, on controller action 23 or on an input-method change (the first two also
// mark the UI pending); any other event goes to the default handler.
// 0x0000000140C6BB70
void sub_0000000140C6BB70(Input_140C6BD90* p, Event_140C6BB70* pEvent)
{
    bool bClose = false;
    if (pEvent->manager == HashName_140C6BB70("ModalMessage") && pEvent->event == HashName_140C6BB70("Dismiss"))
        bClose = true;
    if (pEvent->manager == HashName_140C6BB70("InputMessage"))
    {
        Action_140C6BB70* pAction = (Action_140C6BB70*)pEvent->data;
        if (pEvent->event == HashName_140C6BB70("ControllerActionBegin") && pAction->nAction == 0x17)
            bClose = true;
    }
    if (pEvent->manager == HashName_140C6BB70("SystemMessage") && pEvent->event == HashName_140C6BB70("InputMethodChanged"))
    {
        sub_0000000140C6BD90(p);
        return;
    }
    if (!bClose)
    {
        sub_0000000140605CA0(p, pEvent);
        return;
    }
    if (g_0000000141E076A8)
        g_0000000141E076A8->pending = true;
    sub_0000000140C6BD90(p);
}
