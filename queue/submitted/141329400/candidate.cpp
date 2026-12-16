struct SettingState_141329400
{
    char unk0x000[0x178];
    unsigned char nFirst;
    unsigned char nSecond;
};

struct SettingOwner_141329400
{
    char unk0x00[0x8];
    SettingState_141329400* pState;
};

struct Stream_1410E8510;

Stream_1410E8510* sub_00000001410E8510(Stream_1410E8510* pStream, char nChar);   // 0x00000001410E8510
void sub_0000000141128F40(void* pTarget, int nValue);   // 0x0000000141128F40

// 0x0000000141329400
void sub_0000000141329400(SettingOwner_141329400* pOwner, Stream_1410E8510* pTarget, const bool* pUseFirstSetter, const bool* pUseFirstSetting)
{
    unsigned char nValue = pOwner->pState->nSecond;
    if (*pUseFirstSetting)
    {
        nValue = pOwner->pState->nFirst;
    }

    if (*pUseFirstSetter)
    {
        sub_00000001410E8510(pTarget, nValue);
    }
    else
    {
        sub_0000000141128F40(pTarget, nValue);
    }
}
