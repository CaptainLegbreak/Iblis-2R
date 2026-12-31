#include "D2Assert.h"

struct Table_140761FF0;
struct D2DataTablesStrc
{
    char unk0x000[0x130];
    const Table_140761FF0* pTable;          // 0x0130: codes of the stats
    char unk0x138[0x180 - 0x138];
    const Table_140761FF0* hSkillCodeIdx;   // 0x0180
    char unk0x188[0x1B8 - 0x188];
    void* hStatNameIdx;                     // 0x01B8
    char unk0x1C0[0x1138 - 0x1C0];
    void* hMissileNameIdx;                  // 0x1138
    char unk0x1140[0x1270 - 0x1140];
    void* pLookup12A8;                    // 0x1270
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

typedef int (*Resolve_14028C4A0)(unsigned char nVersion, const char* szText, int* pError);

int sub_00000001407622C0(void* pTable, const char* szName);   // 0x00000001407622C0
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
int sub_00000001414E6E40(const char* szFirst, const char* szSecond);   // 0x00000001414E6E40
int sub_0000000140278A70(unsigned char nVersion, int nKind, void* pText, void* pError);   // 0x0000000140278A70

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// Turns up to four characters into a code, filled up with spaces.
inline void DATATBLS_TextToCode(const char* szText, unsigned int* pCode)
{
    char* pOut = (char*)pCode;
    if (!szText[0])
    {
        pOut[0] = ' ';
        pOut[1] = ' ';
        pOut[2] = ' ';
        pOut[3] = ' ';
        return;
    }
    pOut[0] = szText[0];
    if (!szText[1])
    {
        pOut[1] = ' ';
        pOut[2] = ' ';
        pOut[3] = ' ';
        return;
    }
    pOut[1] = szText[1];
    if (!szText[2])
    {
        pOut[2] = ' ';
        pOut[3] = ' ';
        return;
    }
    pOut[2] = szText[2];
    if (!szText[3])
    {
        pOut[3] = ' ';
        return;
    }
    pOut[3] = szText[3];
}

inline int DATATBLS_GetConditionFromText(const char* szText)
{
    if (sub_00000001414E6E40(szText, "IsType") == 0)
        return 0;
    if (sub_00000001414E6E40(szText, "IsClass") == 0)
        return 1;
    if (sub_00000001414E6E40(szText, "Desecrated") == 0)
        return 2;
    if (sub_00000001414E6E40(szText, "MonsterTestElite") == 0)
        return 3;
    if (sub_00000001414E6E40(szText, "ItemIsType") == 0)
        return 4;
    if (sub_00000001414E6E40(szText, "ItemIsModType") == 0)
        return 5;
    if (sub_00000001414E6E40(szText, "Difficulty") == 0)
        return 6;
    if (sub_00000001414E6E40(szText, "IsDesecratedZonesEnabled") == 0)
        return 7;
    return -1;
}

// Resolves one word of a formula in the data tables: a stat, a missile, a skill or a condition, by its place in the call.
// 0x000000014028C4A0
bool sub_000000014028C4A0(unsigned char nVersion, const char* szText, int* pResult, int* pError, int nUnknown20, int nUnknown28, int nUnknown30, void* pUnknown38, Resolve_14028C4A0 pfnResolve)
{
    D2DataTablesStrc* pTables = DATATBLS_GetDataTables(nVersion);
    if (nUnknown20 == 1)
    {
        switch (nUnknown28)
        {
        case 3:
            if (nUnknown30 == 0)
            {
                *pResult = sub_00000001407622C0(pTables->hStatNameIdx, szText);
                if (*pResult >= 0)
                    *pError = 1;
                return true;
            }
            else
            {
                unsigned int nCode;
                DATATBLS_TextToCode(szText, &nCode);
                *pResult = sub_0000000140761FF0(pTables->pTable, nCode);
                if (*pResult >= 0)
                    *pError = 0;
                return true;
            }
            break;
        case 4:
            if (nUnknown30 == 0)
            {
                *pResult = sub_00000001407622C0(pTables->hMissileNameIdx, szText);
                if (*pResult >= 0)
                    *pError = 1;
                return true;
            }
            else
            {
                unsigned int nCode;
                DATATBLS_TextToCode(szText, &nCode);
                *pResult = sub_0000000140761FF0(pTables->hSkillCodeIdx, nCode);
                if (*pResult >= 0)
                    *pError = 0;
                return true;
            }
            break;
        case 5:
            if (nUnknown30 == 0)
            {
                *pResult = sub_00000001407622C0(pTables->pLookup12A8, szText);
                if (*pResult >= 0)
                    *pError = 1;
                return true;
            }
            else
            {
                if (sub_00000001414E6E40(szText, "base") == 0)
                    *pResult = 1;
                else if (sub_00000001414E6E40(szText, "mod") == 0)
                    *pResult = 2;
                else if (sub_00000001414E6E40(szText, "accr") == 0)
                    *pResult = 0;
                else
                    *pResult = -1;
                *pError = 1;
                return true;
            }
            break;
        case 6:
            if (nUnknown30 == 0)
            {
                *pResult = sub_00000001407622C0(pTables->hStatNameIdx, szText);
                if (*pResult >= 0)
                    *pError = 1;
                return true;
            }
            else if (nUnknown30 == 1)
            {
                *pResult = pfnResolve(nVersion, szText, pError);
                return true;
            }
            else
            {
                unsigned int nCode;
                DATATBLS_TextToCode(szText, &nCode);
                *pResult = sub_0000000140761FF0(pTables->pTable, nCode);
                if (*pResult >= 0)
                    *pError = 0;
                return true;
            }
            break;
        case 7:
            if (nUnknown30 == 0)
            {
                *pResult = sub_00000001407622C0(pTables->hStatNameIdx, szText);
                if (*pResult >= 0)
                    *pError = 1;
                return true;
            }
            else
            {
                unsigned int nCode;
                DATATBLS_TextToCode(szText, &nCode);
                *pResult = sub_0000000140761FF0(pTables->pTable, nCode);
                if (*pResult >= 0)
                    *pError = 0;
                return true;
            }
            break;
        case 8:
            if (nUnknown30 == 0)
            {
                *pResult = DATATBLS_GetConditionFromText(szText);
                if (*pResult >= 0)
                {
                    *(int*)pUnknown38 = *pResult;
                    *pError = 1;
                }
                return true;
            }
            else
            {
                *pResult = sub_0000000140278A70(nVersion, *(int*)pUnknown38, (void*)szText, pError);
                return true;
            }
            break;
        }
    }
    return false;
}
