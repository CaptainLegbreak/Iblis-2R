struct StringView_0000000140077380
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct SkillManaRecord_1401C1F70
{
    char _unk0x00[0x226];
    short nMinMana;                         // 0x226
    short nManaShift;                       // 0x228
    short nMana;                            // 0x22A
    short nManaPerLevel;                    // 0x22C
};

extern void* g_00000001419018F8;   // 0x00000001419018F8
int sub_00000001401CFEF0(char*, const char*, ...);   // 0x00000001401CFEF0
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
const char* StrGetStringByKey(const StringView_0000000140077380& tKey);   // 0x0000000140477D70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
void sub_00000001401C10E0(char*, unsigned short, int, bool);   // 0x00000001401C10E0
void sub_00000001401C11B0(char* szOut, unsigned short wPrefix, unsigned short wSuffix, int nValue, int nScale, bool bPlus);   // 0x00000001401C11B0

inline void AppendText(char* szOut, const char* szText)
{
    sub_0000000140B4BB80(szOut, 2048, szText);
}

inline void AppendKey(char* szOut, unsigned short wKey)
{
    AppendText(szOut, (const char*)sub_0000000140477C70(wKey, g_00000001419018F8));
}

inline void AppendName(char* szOut, const StringView_0000000140077380& tName)
{
    AppendText(szOut, StrGetStringByKey(tName));
}

inline int FormatWhole(char* szOut, int nWhole)
{
    return sub_00000001401CFEF0(szOut, "%d", nWhole);
}

// The mana a skill takes for each second it is held.
inline void AppendManaPerSecond(char* szOut, int nMana)
{
    char szNumber[32];
    FormatWhole(szNumber, nMana);
    AppendKey(szOut, 0x5304);
    AppendText(szOut, szNumber);
    AppendName(szOut, {"space", 5});
    AppendKey(szOut, 0x5300);
    AppendKey(szOut, 0x5305);
    AppendName(szOut, {"newline", 7});
}

inline int FormatDecimal(char* szOut, int nWhole, int nTenths)
{
    if (nWhole != 0 || nTenths != 0)
    {
        if (nTenths != 0)
            return sub_00000001401CFEF0(szOut, "%d.%d", nWhole, nTenths);
        return FormatWhole(szOut, nWhole);
    }
    return 0;
}

// A number with one decimal place, which is left out when it is zero.
inline void AppendDecimal(char* szOut, unsigned short wKey, int nWhole, int nTenths)
{
    if (nWhole != 0 || nTenths > 0)
    {
        char szNumber[32];
        FormatDecimal(szNumber, nWhole, nTenths);
        AppendKey(szOut, wKey);
        AppendText(szOut, szNumber);
        AppendName(szOut, {"newline", 7});
    }
}

// 0x00000001401C1F70
void SKILLDESC_AppendManaCost(char* szOut, unsigned short wKey, const SkillManaRecord_1401C1F70* pRecord, int nLevel, int nDivisor, int nPerSecond)
{
    if (!pRecord->nMana && !pRecord->nManaPerLevel)
        return;
    if (nPerSecond)
    {
        AppendManaPerSecond(szOut, nPerSecond);
        return;
    }
    if (!wKey)
        return;
    const int nStep = pRecord->nManaPerLevel << pRecord->nManaShift;
    int nMana = (pRecord->nMana + (nLevel - 1) * pRecord->nManaPerLevel) << pRecord->nManaShift;
    nMana = pRecord->nMinMana << 8 > nMana ? pRecord->nMinMana << 8 : nMana;
    if (pRecord->nManaShift == 8 || nStep > 256 || nMana > 0x1900)
    {
        sub_00000001401C10E0(szOut, wKey, nMana >> 8, false);
        return;
    }
    if (nDivisor <= 10)
    {
        const int nTenths = nMana % 256 * 10 / 256;
        AppendDecimal(szOut, wKey, nMana / 256, nTenths);
    }
    else
    {
        sub_00000001401C11B0(szOut, wKey, 0x1506, nMana, nDivisor, false);
    }
}
