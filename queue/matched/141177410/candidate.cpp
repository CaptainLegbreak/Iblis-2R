struct Check_141177410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct Settings_141177410
{
    char _pad00[0x10];
    unsigned int nFlags;            // 0x10
    char _pad14[0x20 - 0x14];
    Check_141177410* pCheck;               // 0x20
};

extern Settings_141177410* g_0000000141E0F918;   // 0x0000000141E0F918

// 0x0000000141177410
bool sub_0000000141177410(Settings_141177410* pSettings)
{
    const bool bEnabled = ((pSettings->nFlags >> 2) & 1) != 0;
    if (!bEnabled)
    {
        return true;
    }
    Check_141177410* pCheck = pSettings->pCheck;
    if (pCheck == nullptr)
    {
        pCheck = g_0000000141E0F918->pCheck;
    }
    if (pCheck->Slot4())
    {
        return true;
    }
    return false;
}
