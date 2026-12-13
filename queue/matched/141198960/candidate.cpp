struct Check_141198960
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct Settings_141198960
{
    char _pad00[0x10];
    unsigned int nFlags;            // 0x10
    char _pad14[0x50 - 0x14];
    Check_141198960* pCheck;               // 0x50
};

extern Settings_141198960* g_0000000141E0F990;   // 0x0000000141E0F990

// 0x0000000141198960
bool sub_0000000141198960(Settings_141198960* pSettings)
{
    const bool bEnabled = ((pSettings->nFlags >> 8) & 1) != 0;
    if (!bEnabled)
    {
        return true;
    }
    Check_141198960* pCheck = pSettings->pCheck;
    if (pCheck == nullptr)
    {
        pCheck = g_0000000141E0F990->pCheck;
    }
    if (pCheck->Slot4())
    {
        return true;
    }
    return false;
}
