extern "C" int __cdecl memcmp(const void* a, const void* b, unsigned long long n);
#pragma intrinsic(memcmp)
// Checks a patch configuration: a patch size without its manifest key is logged and rejected.
struct Key_0000000140B4FF00
{
    unsigned long long nLow;
    unsigned long long nHigh;
};
extern const Key_0000000140B4FF00 g_00000001416A74A8;   // 0x00000001416A74A8
void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct PatchConfig_0000000140B4FF00
{
    char unk0x00[0x18];
    Key_0000000140B4FF00 sizeManifestKey;   // 0x18
    int nSize;   // 0x28
};
struct Owner_0000000140B4FF00
{
    void* p0;   // 0x00
    PatchConfig_0000000140B4FF00* pConfig;   // 0x08
};

// 0x0000000140B4FF00
bool sub_0000000140B4FF00(Owner_0000000140B4FF00* pThis)
{
    PatchConfig_0000000140B4FF00* pConfig = pThis->pConfig;
    if (pConfig->nSize && memcmp(&pConfig->sizeManifestKey, &g_00000001416A74A8, sizeof(Key_0000000140B4FF00)) == 0)
    {
        sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid patch config. Patch size manifest Key is missing, but Size was specified.");
        return false;
    }
    return true;
}
