extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141EBD620;   // 0x0000000141EBD620

struct Settings_141340170
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

struct Handler_141340170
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
    virtual void OnEvent();
};

struct Owner_141340170
{
    char pad000[0xE8];
    Settings_141340170* pSettingsE8;        // 0xE8
    char pad0F0[0xF8 - 0xF0];
    Settings_141340170* pSettingsF8;        // 0xF8
    char pad100[0x1F8 - 0x100];
    Handler_141340170* pHandler;            // 0x1F8
};

struct Wrapper_141340170
{
    void* p0;
    Owner_141340170* pOwner;                // 0x08
};

// 0x0000000141340170
bool sub_0000000141340170(Wrapper_141340170* pThis)
{
    Owner_141340170* pOwner = pThis->pOwner;
    Settings_141340170* pF8 = pOwner->pSettingsF8;
    if (pF8 && (bool)((pF8->nFlags >> 4) & 1) && g_0000000141EBD620)
        GetCurrentThreadId();
    if (pOwner->pSettingsF8->bEnabled)
    {
        Settings_141340170* pE8 = pOwner->pSettingsE8;
        if (pE8 && (bool)((pE8->nFlags >> 4) & 1) && g_0000000141EBD620)
            GetCurrentThreadId();
        if (pOwner->pSettingsE8->bEnabled)
            pOwner->pHandler->OnEvent();
    }
    return true;
}
