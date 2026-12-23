// After Iblis-Codex's SKILLDESC_AppendManaCost (1.14d, Source/D2Client/UI/SkillDesc.cpp): appends a skill's mana cost
// line. D2R passes the label string id in (the caller looked it up) and writes UTF-8 text.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
extern void* g_00000001419F0968; // 0x00000001419F0968
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
void sub_0000000140203EC0(char* output, unsigned short prefix, int value, bool sign);   // 0x0000000140203EC0
void sub_0000000140203F90(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nScale, bool bPlus);   // 0x0000000140203F90

struct D2SkillsTxt
{
    char pad000[0x226];
    short wMinMana;                         // 0x226
    short nManaShift;                       // 0x228
    short wMana;                            // 0x22A
    short wLevelMana;                       // 0x22C
};

inline const char* GetString_140204D50(unsigned short wKey)
{
    return (const char*)sub_00000001404C3B50(wKey, g_00000001419F0968);
}

inline const char* Lookup_140204D50(const char* szKey, unsigned long long nSize)
{
    StringView_1401EB9D0 tKey = { szKey, nSize };
    return (const char*)sub_00000001404C3C50(&tKey);
}

inline void SKILLDESC_AppendManaValue(char* szOut, int nValue)
{
    char szNumber[32];
    sub_0000000140212F60(szNumber, "%d", nValue);
    sub_0000000140BC5F20(szOut, 0x800, GetString_140204D50(0x5304));
    sub_0000000140BC5F20(szOut, 0x800, szNumber);
    sub_0000000140BC5F20(szOut, 0x800, Lookup_140204D50("space", 5));
    sub_0000000140BC5F20(szOut, 0x800, GetString_140204D50(0x5300));
    sub_0000000140BC5F20(szOut, 0x800, GetString_140204D50(0x5305));
    sub_0000000140BC5F20(szOut, 0x800, Lookup_140204D50("newline", 7));
}

inline void SKILLDESC_AppendLabelDecimal(unsigned short wLabel, char* szOut, int nWhole, int nTenths)
{
    if (!nWhole && nTenths <= 0)
        return;
    char szNumber[32];
    if (nTenths)
        sub_0000000140212F60(szNumber, "%d.%d", nWhole, nTenths);
    else
        sub_0000000140212F60(szNumber, "%d", nWhole);
    sub_0000000140BC5F20(szOut, 0x800, GetString_140204D50(wLabel));
    sub_0000000140BC5F20(szOut, 0x800, szNumber);
    sub_0000000140BC5F20(szOut, 0x800, Lookup_140204D50("newline", 7));
}

// 0x0000000140204D50
void sub_0000000140204D50(char* szOut, unsigned short wStrMana, D2SkillsTxt* pSkillsTxt, int nLevel, int nMultiplier, int nValue)
{
    const short nMana = pSkillsTxt->wMana;
    if (!nMana && !pSkillsTxt->wLevelMana)
        return;

    if (nValue)
    {
        SKILLDESC_AppendManaValue(szOut, nValue);
        return;
    }

    if (!wStrMana)
        return;

    const int nShift = pSkillsTxt->nManaShift;
    unsigned int nLevelMana = pSkillsTxt->wLevelMana;
    int nCost = ((nLevel - 1) * nLevelMana + nMana) << nShift;
    const int nMinCost = pSkillsTxt->wMinMana << 8;
    if (nMinCost > nCost)
        nCost = nMinCost;

    if (nShift == 8 || (nLevelMana << nShift) > 0x100 || nCost > 0x1900)
    {
        sub_0000000140203EC0(szOut, wStrMana, nCost >> 8, false);
        return;
    }

    if (nMultiplier <= 10)
    {
        SKILLDESC_AppendLabelDecimal(wStrMana, szOut, nCost / 256, nCost % 10 * 256 / 256);
        return;
    }

    sub_0000000140203F90(szOut, wStrMana, 0x1506, nCost, nMultiplier, false);
}
