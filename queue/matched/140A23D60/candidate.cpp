struct Checker_140A23D60
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Defaults_140A23D60
{
    char pad0[0x20];
    Checker_140A23D60* pChecker;   // 0x20
};

extern Defaults_140A23D60* g_0000000141CFBD78;   // 0x0000000141CFBD78

struct Settings_140A23D60
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x20 - 0x14];
    Checker_140A23D60* pChecker;   // 0x20
};

// 0x0000000140A23D60
bool sub_0000000140A23D60(Settings_140A23D60* pSettings)
{
    // The flag is narrowed to a byte before the test, as the original reads it.
    if ((unsigned char)((pSettings->nFlags >> 2) & 1))
    {
        Checker_140A23D60* pChecker = pSettings->pChecker;
        if (pChecker == nullptr)
            pChecker = g_0000000141CFBD78->pChecker;
        if (!pChecker->IsReady())
            return false;
    }
    return true;
}
