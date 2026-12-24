typedef unsigned char uint8_t;
typedef long long __time64_t;

__time64_t common_time(__time64_t* pTime);   // 0x00000001414E7F94

struct Defaults_14027B070 { char aData[0x50]; };

struct Config_14027B070
{
    char unk0x00[0x28];
    Defaults_14027B070 aDefaults2[3];       // 0x28
    Defaults_14027B070 aDefaults3[3];       // 0x118
};

Config_14027B070* sub_0000000140279E90(__time64_t nTime, int nFlags);   // 0x0000000140279E90
void sub_0000000140279340(void* pName, const char* szFormat, ...);   // 0x0000000140279340

// 0x000000014027B070
Defaults_14027B070* sub_000000014027B070(uint8_t nVersion, int nIndex)
{
    __time64_t nNow = common_time(nullptr);
    Config_14027B070* pConfig = sub_0000000140279E90(nNow, 0);
    if (!pConfig)
    {
        sub_0000000140279340((void*)"Desecrate", "sGetDefaults - No config found.");
        return nullptr;
    }

    switch (nVersion)
    {
    case 2:
        return &pConfig->aDefaults2[nIndex];
    case 3:
        return &pConfig->aDefaults3[nIndex];
    }
    return nullptr;
}
