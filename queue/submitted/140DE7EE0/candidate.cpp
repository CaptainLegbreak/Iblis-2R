// Reports the current value of a setting, from the active override when one applies.
struct Table_140DE7EE0
{
    char aPad0[0x28];
    int nValue;
    unsigned int nCount;
};

struct Override_140DE7EE0
{
    char aPad0[0x240];
    int nValue;
    char aPad244[0x4];
    Table_140DE7EE0* pTable;
    char aPad250[0x26C];
    unsigned int nIndex;
};

struct Settings_140DE7EE0
{
    char aPad0[0x5C];
    int nValue;
    char aPad60[0x458];
    Override_140DE7EE0* pOverride;
};

// 0x0000000140DE7EE0
int sub_0000000140DE7EE0(Settings_140DE7EE0* pSettings, int* pValue)
{
    if (!pValue)
        return 0x25;

    Override_140DE7EE0* pOverride = pSettings->pOverride;
    if (pOverride)
    {
        Table_140DE7EE0* pTable = pOverride->pTable;
        *pValue = pTable->nCount > pOverride->nIndex ? pTable->nValue : pOverride->nValue;
    }
    else
    {
        *pValue = pSettings->nValue;
    }
    return 0;
}
