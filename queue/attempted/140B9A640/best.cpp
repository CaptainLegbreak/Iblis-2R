struct sub_0000000140B9A640_Settings
{
    char aUnk00[0x3A6];
    bool bOptionA;                          // 0x3A6
    char aUnk3A7[8];
    bool bOptionB;                          // 0x3AF
};

struct sub_0000000140B9A640_Client
{
    char aUnk00[0x18];
    sub_0000000140B9A640_Settings* pSettings;   // 0x18
    char aUnk20[0x140];
    int nMode;                              // 0x160
    char aUnk164[0xAD7 - 0x164];
    bool bReady;                            // 0xAD7
    char aUnkAD8[0x1275 - 0xAD8];
    bool bAllowed;                          // 0x1275
};

// 0x0000000140B9A640
bool sub_0000000140B9A640(sub_0000000140B9A640_Client* pClient)
{
    if (!pClient->bReady || pClient->nMode < 0x190)
        return false;
    switch (pClient->nMode)
    {
    case 0x191:
        if (!pClient->pSettings->bOptionB)
            return true;
        break;
    case 0x197:
        if (!pClient->pSettings->bOptionA)
            return true;
        break;
    default:
        return true;
    }
    return pClient->bAllowed;
}
