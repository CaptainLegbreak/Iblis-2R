// 0x000000014013FE40  may the unit be used here: true unless one of the active rules matches it (a matching rule
// with a zero limit blocks at once; otherwise only when nothing else matched)
struct Settings_077F30
{
    char pad0[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
bool sub_00000001402CB910(unsigned char nMode, int nKind);   // 0x00000001402CB910

struct Unit;
struct Record_14013FE40
{
    char pad000[0x13A];
    bool bExempt;                       // 0x13A
};
struct Info_14013FE40
{
    void* p00;                          // 0x00
    Record_14013FE40* pRecord;          // 0x08
    void* p10;
    void* p18;
    void* p20;
    void* p28;
};
struct Rule_14013FE40
{
    bool bActive;                       // 0x00
    char pad01[0x30 - 0x01];
    int nLimit;                         // 0x30
    char pad34[0x108 - 0x34];
};
struct Rules_14013FE40
{
    Rule_14013FE40* pData;              // 0x00
    unsigned long long nCount;          // 0x08
};
struct Owner_14013FE40;

Rules_14013FE40* sub_000000014013F7D0(Owner_14013FE40* pOwner);                  // 0x000000014013F7D0
// iblis: differs the same object seen through this vector element
void sub_000000014013EB50(Info_14013FE40* pInfo, Unit* pUnit);                   // 0x000000014013EB50
bool sub_000000014013ED80(Rule_14013FE40* pRule, Info_14013FE40* pInfo);         // 0x000000014013ED80

// 0x000000014013FE40
bool sub_000000014013FE40(Owner_14013FE40* pOwner, Unit* pUnit)
{
    if (!pUnit || !sub_00000001402CB910(g_0000000141E11688->n5C, 8))
        return true;
    Rules_14013FE40* pRules = sub_000000014013F7D0(pOwner);
    if (!pRules->nCount)
        return true;
    Info_14013FE40 tInfo;
    sub_000000014013EB50(&tInfo, pUnit);
    if (tInfo.pRecord->bExempt)
        return true;
    bool bMatched = false;
    for (Rule_14013FE40* pRule = pRules->pData, *pEnd = pRule + pRules->nCount; pRule != pEnd; ++pRule)
    {
        if (!pRule->bActive)
            continue;
        if (bMatched && pRule->nLimit)
            continue;
        if (sub_000000014013ED80(pRule, &tInfo))
        {
            if (!pRule->nLimit)
                return true;
            bMatched = true;
        }
    }
    return !bMatched;
}
