struct Checker_140A21ED0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool IsReady();
};

struct Defaults_140A21ED0
{
    char pad0[0x48];
    Checker_140A21ED0* pChecker;   // 0x48
};

extern Defaults_140A21ED0* g_0000000141CFBDA8;   // 0x0000000141CFBDA8

struct Settings_140A21ED0
{
    char pad0[0x10];
    unsigned int nFlags;   // 0x10
    char pad14[0x48 - 0x14];
    Checker_140A21ED0* pChecker;   // 0x48
};

// 0x0000000140A21ED0
bool sub_0000000140A21ED0(Settings_140A21ED0* pSettings)
{
    // The flag is narrowed to a byte before the test, as the original reads it.
    if ((unsigned char)((pSettings->nFlags >> 8) & 1))
    {
        Checker_140A21ED0* pChecker = pSettings->pChecker;
        if (pChecker == nullptr)
            pChecker = g_0000000141CFBDA8->pChecker;
        if (!pChecker->IsReady())
            return false;
    }
    return true;
}
