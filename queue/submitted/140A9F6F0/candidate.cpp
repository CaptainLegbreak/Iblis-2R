struct Checker_140A9F6F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Defaults_140A9F6F0
{
    char pad0[0x30];
    Checker_140A9F6F0* pChecker;   // 0x30
};

extern Defaults_140A9F6F0* g_0000000141DEAFC8;   // 0x0000000141DEAFC8

struct Settings_140A9F6F0
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x30 - 0x14];
    Checker_140A9F6F0* pChecker;   // 0x30
};

// 0x0000000140A9F6F0
bool sub_0000000140A9F6F0(Settings_140A9F6F0* pSettings)
{
    // The flag is narrowed to a byte before the test, as the original reads it.
    if ((unsigned char)((pSettings->nFlags >> 3) & 1))
    {
        Checker_140A9F6F0* pChecker = pSettings->pChecker;
        if (pChecker == nullptr)
            pChecker = g_0000000141DEAFC8->pChecker;
        if (!pChecker->IsReady())
            return false;
    }
    return true;
}
