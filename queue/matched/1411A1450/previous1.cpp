struct Check_1411A1450
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct Settings_1411A1450
{
    char _pad00[0x10];
    unsigned int nFlags;            // 0x10
    char _pad14[0x40 - 0x14];
    Check_1411A1450* pCheck;               // 0x40
};

extern Settings_1411A1450* g_0000000141E0FA20;   // 0x0000000141E0FA20

// 0x00000001411A1450
bool sub_00000001411A1450(Settings_1411A1450* pSettings)
{
    const bool bEnabled = ((pSettings->nFlags >> 4) & 1) != 0;
    if (!bEnabled)
    {
        return true;
    }
    Check_1411A1450* pCheck = pSettings->pCheck;
    if (pCheck == nullptr)
    {
        pCheck = g_0000000141E0FA20->pCheck;
    }
    if (pCheck->Slot4())
    {
        return true;
    }
    return false;
}
