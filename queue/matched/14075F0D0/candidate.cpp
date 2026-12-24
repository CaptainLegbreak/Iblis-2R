void sub_0000000140B3FF50(char nPad, float fLeft, float fRight);   // 0x0000000140B3FF50

struct Setting_000000014075F0D0
{
    unsigned char nChannel;
    float fFirst;
    float fSecond;
};

struct Owner_000000014075F0D0
{
    void* pUnknown;
    Setting_000000014075F0D0 setting;   // 0x08
};

// 0x000000014075F0D0
bool sub_000000014075F0D0(Owner_000000014075F0D0* pOwner)
{
    Setting_000000014075F0D0 setting = pOwner->setting;
    sub_0000000140B3FF50(setting.nChannel, 0.0f, 0.0f);
    sub_0000000140B3FF50(setting.nChannel, setting.fFirst, setting.fSecond);
    return true;
}
