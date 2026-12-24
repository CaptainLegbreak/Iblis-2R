struct SettingState_1412A2E30
{
    char unk0x000[0x178];
    unsigned char nFirst;
    unsigned char nSecond;
};

struct SettingOwner_1412A2E30
{
    char unk0x00[0x8];
    SettingState_1412A2E30* pState;
};

struct Stream_141064240;

Stream_141064240* sub_0000000141064240(Stream_141064240* pStream, char nChar);   // 0x0000000141064240
void sub_00000001410A4810(void* pTarget, int nValue);   // 0x00000001410A4810

// 0x00000001412A2E30
void sub_00000001412A2E30(SettingOwner_1412A2E30* pOwner, Stream_141064240* pTarget, const bool* pUseFirstSetter, const bool* pUseFirstSetting)
{
    unsigned char nValue = pOwner->pState->nSecond;
    if (*pUseFirstSetting)
    {
        nValue = pOwner->pState->nFirst;
    }

    if (*pUseFirstSetter)
    {
        sub_0000000141064240(pTarget, nValue);
    }
    else
    {
        sub_00000001410A4810(pTarget, nValue);
    }
}
