struct D2UnitStrc;

struct D2UnitDataStrc_14037EA50
{
    int nUnused00;                          // 0x00
    volatile unsigned int dwFlags;                 // 0x04
};

struct D2UnitSearchStrc_140310830
{
    int bFound;                             // 0x00
    char pad04[4];                          // 0x04
    D2UnitStrc* pUnit;                      // 0x08
};

D2UnitDataStrc_14037EA50* sub_000000014037EA50(D2UnitStrc* pUnit);   // 0x000000014037EA50
// iblis: differs this unit's own view of the types; same registers and sizes

// Inlined across files (LTCG).
inline unsigned int sub_UnitData_GetFlag8(D2UnitDataStrc_14037EA50* pData)
{
    { unsigned int tResult = pData->dwFlags & 8; return tResult; }
}

// 0x0000000140310830
void sub_0000000140310830(void* pContext, D2UnitStrc* pUnit, D2UnitSearchStrc_140310830* pSearch)
{
    D2UnitStrc* pOther = pSearch->pUnit;
    D2UnitDataStrc_14037EA50* pData = sub_000000014037EA50(pOther);
    if (pOther != pUnit && pData && sub_UnitData_GetFlag8(pData))
    {
        pSearch->bFound = 1;
    }
}
