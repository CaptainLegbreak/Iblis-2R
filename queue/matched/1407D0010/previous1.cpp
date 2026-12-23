void sub_0000000140BBA000(unsigned char nChannel, float fFirst, float fSecond);   // 0x0000000140BBA000

struct Setting_00000001407D0010
{
    unsigned char nChannel;
    float fFirst;
    float fSecond;
};

struct Owner_00000001407D0010
{
    void* pUnknown;
    Setting_00000001407D0010 setting;   // 0x08
};

// 0x00000001407D0010
bool sub_00000001407D0010(Owner_00000001407D0010* pOwner)
{
    Setting_00000001407D0010 setting = pOwner->setting;
    sub_0000000140BBA000(setting.nChannel, 0.0f, 0.0f);
    sub_0000000140BBA000(setting.nChannel, setting.fFirst, setting.fSecond);
    return true;
}
