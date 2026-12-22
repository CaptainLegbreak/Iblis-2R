struct Check_14124E340
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Slot4();
};

struct Settings_14124E340
{
    char _pad00[0x10];
    unsigned int nFlags;            // 0x10
    char _pad14[0x28 - 0x14];
    Check_14124E340* pCheck;               // 0x28
};

extern Settings_14124E340* g_0000000141E10108;   // 0x0000000141E10108

// 0x000000014124E340
bool sub_000000014124E340(Settings_14124E340* pSettings)
{
    const bool bEnabled = ((pSettings->nFlags >> 2) & 1) != 0;
    if (!bEnabled)
    {
        return true;
    }
    Check_14124E340* pCheck = pSettings->pCheck;
    if (pCheck == nullptr)
    {
        pCheck = g_0000000141E10108->pCheck;
    }
    if (pCheck->Slot4())
    {
        return true;
    }
    return false;
}
