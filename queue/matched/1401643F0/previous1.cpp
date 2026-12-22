struct State_00000001401643F0
{
    char pad0x0000[0xDF68];
    bool bVibrating;                        // 0xDF68
};

struct Device_00000001401643F0
{
    long long nId;                          // 0x00
    char pad0x08[0xA0];
};

struct Channel_00000001401643F0
{
    bool bActive;                           // 0x00
    char pad0x01[0x0F];
    long long nDeviceId;                    // 0x10
};

extern Device_00000001401643F0 g_0000000141E29D10[];   // 0x0000000141E29D10
extern Channel_00000001401643F0 g_0000000141D1C820[8];   // 0x0000000141D1C820

State_00000001401643F0* sub_00000001400D4F90(void* pContext);   // 0x00000001400D4F90
// iblis: differs only the flag at +0xDF68 of the returned state is used here
void sub_0000000140BBA000(unsigned char nChannel, float fFirst, float fSecond);   // 0x0000000140BBA000

struct Player_00000001401643F0
{
    char pad0x00[0x0C];
    int nDevice;                            // 0x0C
    int nBusy;                              // 0x10
};

static inline bool ChannelHasDevice_00000001401643F0(unsigned char nChannel, long long nDeviceId)
{
    if (nChannel > 7)
        return false;
    return g_0000000141D1C820[nChannel].bActive && g_0000000141D1C820[nChannel].nDeviceId == nDeviceId;
}

static inline char FindChannel_00000001401643F0(long long nDeviceId)
{
    if (nDeviceId != -1)
    {
        for (char i = 0; i < 8; ++i)
        {
            if (ChannelHasDevice_00000001401643F0(i, nDeviceId))
                return i;
        }
    }
    return -1;
}

// Stops the rumble on the player's controller channel.
// 0x00000001401643F0
bool sub_00000001401643F0(Player_00000001401643F0* pPlayer)
{
    if (pPlayer->nBusy == 0)
    {
        State_00000001401643F0* pState = sub_00000001400D4F90(pPlayer);
        sub_0000000140BBA000(FindChannel_00000001401643F0(g_0000000141E29D10[pPlayer->nDevice].nId), 0.0f, 0.0f);
        pState->bVibrating = true;
    }
    return true;
}
