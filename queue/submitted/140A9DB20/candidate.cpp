struct Checker_140A9DB20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Defaults_140A9DB20
{
    char pad0[0x20];
    Checker_140A9DB20* pChecker;   // 0x20
};

extern Defaults_140A9DB20* g_0000000141DEAFA0;   // 0x0000000141DEAFA0

struct Settings_140A9DB20
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x20 - 0x14];
    Checker_140A9DB20* pChecker;   // 0x20
};

// 0x0000000140A9DB20
bool sub_0000000140A9DB20(Settings_140A9DB20* pSettings)
{
    // The flag is narrowed to a byte before the test, as the original reads it.
    if ((unsigned char)((pSettings->nFlags >> 2) & 1))
    {
        Checker_140A9DB20* pChecker = pSettings->pChecker;
        if (pChecker == nullptr)
            pChecker = g_0000000141DEAFA0->pChecker;
        if (!pChecker->IsReady())
            return false;
    }
    return true;
}
