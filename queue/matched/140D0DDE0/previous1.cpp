struct Control
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9();
    virtual void SetVisible(bool bVisible);     // +0x50
    char pad008[0x572];
    bool inactive;                              // 0x57A
};

struct Input_140D0DDE0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual void Slot8(); virtual void Slot9(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Deactivate();                  // +0xB8
    virtual void Activate();                    // +0xC0
};

struct Target_0000000140CB3B10
{
    char pad000[0x88];
    char tText[0x28];                           // 0x088
};

struct Panel_140D0DDE0
{
    char pad000[0x1E0];
    Input_140D0DDE0* pInput;                    // 0x1E0
    Target_0000000140CB3B10* pTarget;           // 0x1E8
    char pad1F0[0x08];
    Control* pButton;                           // 0x1F8
};

extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40
void sub_0000000140D0DF50(Panel_140D0DDE0* pPanel);   // 0x0000000140D0DF50
void sub_000000014066E0F0(Control* pControl);   // 0x000000014066E0F0
void sub_000000014066E050(Control* pControl);   // 0x000000014066E050
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0
// iblis: differs its definition is a member function (Panel_1406770C0); the object is passed as this, in rcx

// Turns the panel's text input on or off. Off clears the text; with a controller in use the button takes the focus back.
// 0x0000000140D0DDE0
void sub_0000000140D0DDE0(Panel_140D0DDE0* pPanel, bool bActive)
{
    if (bActive)
    {
        pPanel->pInput->Activate();
        sub_0000000140D0DF50(pPanel);
        Control* pButton = pPanel->pButton;
        if (pButton && g_0000000141EBE4B7)
        {
            pButton->inactive = false;
            sub_000000014066E0F0(pButton);
            pPanel->pButton->SetVisible(true);
        }
    }
    else
    {
        pPanel->pInput->Deactivate();
        Target_0000000140CB3B10* pTarget = pPanel->pTarget;
        sub_0000000140069E00(pTarget->tText, g_00000001415F6C40, 0);
        sub_00000001406770C0(pTarget);
        Control* pButton = pPanel->pButton;
        if (pButton && g_0000000141EBE4B7)
        {
            pButton->inactive = true;
            sub_000000014066E050(pButton);
            pPanel->pButton->SetVisible(false);
        }
    }
}
