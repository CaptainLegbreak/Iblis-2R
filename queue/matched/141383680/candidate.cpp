// Starts the UPnP timeout: asks the settings object for "Upnp.Timeout", then arms the timer at +0x18.
struct Settings141383680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Get(void* pKey, int nType, void* pDefault, const char* szName);   // 0x28
};

struct Host141383680
{
    char unk0x000[0x210];
    Settings141383680 settings;   // 0x210
};

extern char g_0000000141800968[];   // 0x0000000141800968
void sub_000000014137D2A0(void* pTimer, int nFlags, unsigned short nPort, void* pAddress, void* pCallback); // 0x000000014137D2A0

struct Upnp141383680
{
    char unk0x00[0x08];
    Host141383680* pHost;     // 0x08
    void* pKey;               // 0x10
    char aTimer[0x40];        // 0x18
    unsigned short nPort;     // 0x58
    char unk0x5A[0x06];
    char aAddress[0x10];      // 0x60
    char aCallback[0x10];     // 0x70
};

// 0x0000000141383680
void sub_0000000141383680(Upnp141383680* pThis)
{
    pThis->pHost->settings.Get(pThis->pKey, 3, g_0000000141800968, "Upnp.Timeout");
    sub_000000014137D2A0(pThis->aTimer, 0, pThis->nPort, pThis->aAddress, pThis->aCallback);
}
