struct Tabs_140C7E210
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Close();                   // +0xB8
    virtual void Open();                    // +0xC0
};
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[16];                       // 0x18

    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct TextBoxWidget
{
    char unk0x00[0x88];
    String_1400357E0 tText;                 // 0x88

    void sub_0000000140607800();   // 0x0000000140607800
};
struct Control
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void SetVisible(bool bVisible); // +0x50
    char pad008[0x57A - 0x08];
    bool inactive;                         // 0x57A
};
void sub_00000001405FE710(Control* pControl);   // 0x00000001405FE710
void sub_00000001405FE7B0(Control* pControl);   // 0x00000001405FE7B0
struct Panel_140C7E210
{
    char pad000[0x190];
    Tabs_140C7E210* pTabs;                   // 0x190
    TextBoxWidget* pText;                   // 0x198
    char pad1A0[8];
    Control* pButton;                       // 0x1A8
};
void sub_0000000140C7E380(Panel_140C7E210* pPanel);   // 0x0000000140C7E380
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern const char g_0000000141568C30[];   // 0x0000000141568C30

inline void SetDisabled(Control* pButton, bool inactive)
{
    pButton->inactive = inactive;
    if (inactive)
        sub_00000001405FE710(pButton);
    else
        sub_00000001405FE7B0(pButton);
}
inline void SetText(TextBoxWidget* pTextBox, const char* szText, unsigned long long nLength)
{
    pTextBox->tText.assign(szText, nLength);
    pTextBox->sub_0000000140607800();
}

// Shows or empties the panel's page, and its button with it.
// 0x0000000140C7E210
void sub_0000000140C7E210(Panel_140C7E210* pPanel, bool bShow)
{
    if (bShow)
    {
        pPanel->pTabs->Open();
        sub_0000000140C7E380(pPanel);
        if (pPanel->pButton && g_0000000141DCF25F)
        {
            SetDisabled(pPanel->pButton, false);
            pPanel->pButton->SetVisible(true);
        }
    }
    else
    {
        pPanel->pTabs->Close();
        SetText(pPanel->pText, g_0000000141568C30, 0);
        if (pPanel->pButton && g_0000000141DCF25F)
        {
            SetDisabled(pPanel->pButton, true);
            pPanel->pButton->SetVisible(false);
        }
    }
}
