struct State_0000000140137FD0
{
    char pad0x0000[0xDF68];
    bool bVibrating;                        // 0xDF68
};

struct Device_0000000140137FD0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};

struct Channel_0000000140137FD0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Device_0000000140137FD0 g_0000000141D3AA90[];   // 0x0000000141D3AA90
extern Channel_0000000140137FD0 g_0000000141C2D670[8];   // 0x0000000141C2D670

State_0000000140137FD0* sub_00000001400BD800(void* pContext);   // 0x00000001400BD800
// iblis: differs only the flag at +0xDF68 of the returned state is used here
void sub_0000000140B3FF50(char nPad, float fLeft, float fRight);   // 0x0000000140B3FF50

struct Player_0000000140137FD0
{
    char pad0x00[0x0C];
    int nDevice;                            // 0x0C
    int nBusy;                              // 0x10
};

static inline bool ChannelHasDevice_0000000140137FD0(unsigned char nChannel, long long nDeviceId)
{
    if (nChannel > 7)
        return false;
    return g_0000000141C2D670[nChannel].bActive && g_0000000141C2D670[nChannel].nDeviceId == nDeviceId;
}

static inline char FindChannel_0000000140137FD0(long long nDeviceId)
{
    if (nDeviceId != -1)
    {
        for (char i = 0; i < 8; ++i)
        {
            if (ChannelHasDevice_0000000140137FD0(i, nDeviceId))
                return i;
        }
    }
    return -1;
}

// Stops the rumble on the player's controller channel.
// 0x0000000140137FD0
bool sub_0000000140137FD0(Player_0000000140137FD0* pPlayer)
{
    if (pPlayer->nBusy == 0)
    {
        State_0000000140137FD0* pState = sub_00000001400BD800(pPlayer);
        sub_0000000140B3FF50(FindChannel_0000000140137FD0(g_0000000141D3AA90[pPlayer->nDevice].nId), 0.0f, 0.0f);
        pState->bVibrating = true;
    }
    return true;
}
