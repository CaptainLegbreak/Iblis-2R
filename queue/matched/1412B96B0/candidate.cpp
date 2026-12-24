extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern volatile long long g_0000000141DCE268;   // 0x0000000141DCE268

struct Settings_1412B96B0
{
    char pad00[0xA8];
    unsigned int nFlags;                    // 0xA8
    char padAC[0x179 - 0xAC];
    bool bEnabled;                          // 0x179
};

struct Handler_1412B96B0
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

struct Owner_1412B96B0
{
    char pad000[0xE8];
    Settings_1412B96B0* pSettingsE8;        // 0xE8
    char pad0F0[0xF8 - 0xF0];
    Settings_1412B96B0* pSettingsF8;        // 0xF8
    char pad100[0x1F8 - 0x100];
    Handler_1412B96B0* pHandler;            // 0x1F8
};

struct Wrapper_1412B96B0
{
    void* p0;
    Owner_1412B96B0* pOwner;                // 0x08
};

// 0x00000001412B96B0
bool sub_00000001412B96B0(Wrapper_1412B96B0* pThis)
{
    Owner_1412B96B0* pOwner = pThis->pOwner;
    Settings_1412B96B0* pF8 = pOwner->pSettingsF8;
    if (pF8 && (bool)((pF8->nFlags >> 4) & 1) && g_0000000141DCE268)
        GetCurrentThreadId();
    if (pOwner->pSettingsF8->bEnabled)
    {
        Settings_1412B96B0* pE8 = pOwner->pSettingsE8;
        if (pE8 && (bool)((pE8->nFlags >> 4) & 1) && g_0000000141DCE268)
            GetCurrentThreadId();
        if (pOwner->pSettingsE8->bEnabled)
            pOwner->pHandler->OnEvent();
    }
    return true;
}
