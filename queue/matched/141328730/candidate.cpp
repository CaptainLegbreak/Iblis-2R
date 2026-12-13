struct Settings_141328730
{
    char unk0x00[0x178];
    int nAlternate;                         // 0x178
    int nDefault;                           // 0x17C
};

struct Owner_141328730
{
    void* pVtbl;                            // 0x00
    Settings_141328730* pSettings;          // 0x08
};

struct Value_141328730
{
    int nValue;                             // 0x00
    int nExtra;                             // 0x04
};

void sub_000000014132F7F0(void* pTarget, Value_141328730* pValue);   // 0x000000014132F7F0

// 0x0000000141328730
void sub_0000000141328730(Owner_141328730* pOwner, void* pTarget, Value_141328730 value, const bool* pAlternate)
{
    Settings_141328730* pSettings = pOwner->pSettings;
    value.nValue = pSettings->nDefault;
    if (*pAlternate)
        value.nValue = pSettings->nAlternate;
    sub_000000014132F7F0(pTarget, &value);
}
