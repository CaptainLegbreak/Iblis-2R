// Picks one of the two byte settings of the owner's state and hands it to one of two setters.

struct SettingState
{
    char unk0x000[0x178];       // 0x000
    unsigned char nFirst;       // 0x178
    unsigned char nSecond;      // 0x179
};

struct SettingOwner
{
    char unk0x00[0x8];          // 0x00
    SettingState* pState;       // 0x08
};

struct SettingTarget;

void sub_00000001410E8510(SettingTarget* pTarget, unsigned char nValue);   // 0x00000001410E8510
void sub_0000000141128F40(SettingTarget* pTarget, int nValue);   // 0x0000000141128F40

// 0x0000000141329400
void sub_0000000141329400(SettingOwner* pOwner, SettingTarget* pTarget, const bool* pUseFirstSetter, const bool* pUseFirstSetting)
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
