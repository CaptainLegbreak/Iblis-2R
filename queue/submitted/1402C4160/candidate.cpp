typedef unsigned char uint8_t;
typedef long long __time64_t;

__time64_t common_time(__time64_t* pTime);   // 0x000000014157A840

struct Defaults_1402C4160 { char aData[0x50]; };

struct Config_1402C4160
{
    char unk0x00[0x28];
    Defaults_1402C4160 aDefaults2[3];       // 0x28
    Defaults_1402C4160 aDefaults3[3];       // 0x118
};

Config_1402C4160* sub_00000001402C2F80(__time64_t nTime, int nFlags);   // 0x00000001402C2F80
void sub_00000001402C2420(void* pName, const char* szFormat, ...);   // 0x00000001402C2420

// 0x00000001402C4160
Defaults_1402C4160* sub_00000001402C4160(uint8_t nVersion, int nIndex)
{
    __time64_t nNow = common_time(nullptr);
    Config_1402C4160* pConfig = sub_00000001402C2F80(nNow, 0);
    if (!pConfig)
    {
        sub_00000001402C2420((void*)"Desecrate", "sGetDefaults - No config found.");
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
