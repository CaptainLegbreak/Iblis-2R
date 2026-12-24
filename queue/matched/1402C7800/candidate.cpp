struct D2UnitStrc;

struct D2UnitDataStrc_1403331D0
{
    int nUnused00;                          // 0x00
    volatile unsigned int dwFlags;                 // 0x04
};

struct D2UnitSearchStrc_1402C7800
{
    int bFound;                             // 0x00
    char pad04[4];                          // 0x04
    D2UnitStrc* pUnit;                      // 0x08
};

D2UnitDataStrc_1403331D0* sub_00000001403331D0(D2UnitStrc* pUnit);   // 0x00000001403331D0
// iblis: differs this unit's own view of the types; same registers and sizes

// Inlined across files (LTCG).
inline unsigned int sub_UnitData_GetFlag8(D2UnitDataStrc_1403331D0* pData)
{
    { unsigned int tResult = pData->dwFlags & 8; return tResult; }
}

// 0x00000001402C7800
void sub_00000001402C7800(void* pContext, D2UnitStrc* pUnit, D2UnitSearchStrc_1402C7800* pSearch)
{
    D2UnitStrc* pOther = pSearch->pUnit;
    D2UnitDataStrc_1403331D0* pData = sub_00000001403331D0(pOther);
    if (pOther != pUnit && pData && sub_UnitData_GetFlag8(pData))
    {
        pSearch->bFound = 1;
    }
}
