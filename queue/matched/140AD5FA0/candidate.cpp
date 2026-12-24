// Checks a patch configuration: a patch size without its manifest key is logged and rejected.
#include <cstring>

struct Key_0000000140AD5FA0
{
    unsigned long long nLow;
    unsigned long long nHigh;
};
extern const Key_0000000140AD5FA0 g_00000001415C1538;   // 0x00000001415C1538
void sub_0000000140B57020(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct PatchConfig_0000000140AD5FA0
{
    char unk0x00[0x18];
    Key_0000000140AD5FA0 sizeManifestKey;   // 0x18
    int nSize;   // 0x28
};
struct Owner_0000000140AD5FA0
{
    void* p0;   // 0x00
    PatchConfig_0000000140AD5FA0* pConfig;   // 0x08
};

// 0x0000000140AD5FA0
bool sub_0000000140AD5FA0(Owner_0000000140AD5FA0* pThis)
{
    PatchConfig_0000000140AD5FA0* pConfig = pThis->pConfig;
    if (pConfig->nSize && memcmp(&pConfig->sizeManifestKey, &g_00000001415C1538, sizeof(Key_0000000140AD5FA0)) == 0)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Invalid patch config. Patch size manifest Key is missing, but Size was specified.");
        return false;
    }
    return true;
}
