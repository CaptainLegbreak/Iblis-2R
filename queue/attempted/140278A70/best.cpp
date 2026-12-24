// Reads the value of a unit condition (the nine kinds that 0x1402790E0 tests) from its text. D2R only.
#include <string.h>
#include "D2Assert.h"

struct Table_140761FF0;

struct D2DataTables
{
    char unk0x0000[0x1360];
    const Table_140761FF0* pItemCodes;  // 0x1360
    char unk0x1368[0x1460 - 0x1368];
    void* pLinker1460;                  // 0x1460
};

struct D2DataTablesSlotStrc
{
    D2DataTables* pDataTables;
    void* pUnused;
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

int sub_00000001414E6E40(const char*, const char*);   // 0x00000001414E6E40
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0
int sub_00000001407622C0(void*, const char*);   // 0x00000001407622C0
int sub_00000001402788A0(unsigned char nVersion, const char* szValue, int* pValid);   // 0x00000001402788A0

inline D2DataTables* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int ParseUnitType(const char* szValue)
{
    if (!sub_00000001414E6E40(szValue, "player"))
        return 0;
    if (!sub_00000001414E6E40(szValue, "monster"))
        return 1;
    if (!sub_00000001414E6E40(szValue, "object"))
        return 2;
    if (!sub_00000001414E6E40(szValue, "missile"))
        return 3;
    if (!sub_00000001414E6E40(szValue, "item"))
        return 4;
    return !sub_00000001414E6E40(szValue, "roomtile") ? 5 : -1;
}
inline int ParseMonsterFlag(const char* szValue)
{
    if (!sub_00000001414E6E40(szValue, "unique"))
        return 8;
    if (!sub_00000001414E6E40(szValue, "champion"))
        return 4;
    if (!sub_00000001414E6E40(szValue, "super"))
        return 2;
    if (!sub_00000001414E6E40(szValue, "minion"))
        return 0x10;
    if (!sub_00000001414E6E40(szValue, "herald"))
        return 0x200;
    return !sub_00000001414E6E40(szValue, "heraldminion") ? 0x400 : -1;
}
inline int ParseItemQuality(const char* szValue)
{
    if (!sub_00000001414E6E40(szValue, "unique"))
        return 7;
    if (!sub_00000001414E6E40(szValue, "set"))
        return 5;
    if (!sub_00000001414E6E40(szValue, "rare"))
        return 6;
    if (!sub_00000001414E6E40(szValue, "magic"))
        return 4;
    if (!sub_00000001414E6E40(szValue, "crafted"))
        return 8;
    if (!sub_00000001414E6E40(szValue, "lowquality"))
        return 1;
    if (!sub_00000001414E6E40(szValue, "normal"))
        return 2;
    if (!sub_00000001414E6E40(szValue, "hiquality"))
        return 3;
    return !sub_00000001414E6E40(szValue, "tempered") ? 9 : -1;
}
inline int ParseDifficulty(const char* szValue)
{
    if (!sub_00000001414E6E40(szValue, "normal"))
        return 0;
    if (!sub_00000001414E6E40(szValue, "nightmare"))
        return 1;
    return !sub_00000001414E6E40(szValue, "hell") ? 2 : -1;
}

// 0x0000000140278A70
int sub_0000000140278A70(unsigned char nVersion, int nType, const char* szValue, int* pValid)
{
    switch (nType)
    {
    case 0:
        *pValid = 1;
        return ParseUnitType(szValue);
    case 1:
        return sub_00000001402788A0(nVersion, szValue, pValid);
    case 3:
        *pValid = 1;
        return ParseMonsterFlag(szValue);
    case 4:
    {
        *pValid = 1;
        D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
        if (!pTables->pItemCodes || strlen(szValue) > 4)
            return -1;
        const char* s = szValue;
        char code[4];
        if (!s[0])
        {
            code[0] = ' ';
            code[1] = ' ';
            code[2] = ' ';
            code[3] = ' ';
        }
        else
        {
            code[0] = s[0];
            if (!s[1])
            {
                code[1] = ' ';
                code[2] = ' ';
                code[3] = ' ';
            }
            else
            {
                code[1] = s[1];
                if (!s[2])
                {
                    code[2] = ' ';
                    code[3] = ' ';
                }
                else
                {
                    code[2] = s[2];
                    code[3] = s[3] == 0 ? ' ' : s[3];
                }
            }
        }
        unsigned int dwCode;
        memcpy(&dwCode, code, 4);
        const int nIndex = sub_0000000140761FF0(pTables->pItemCodes, dwCode);
        if (nIndex >= 0)
            return nIndex;
        return -1;
    }
    case 5:
        *pValid = 1;
        return ParseItemQuality(szValue);
    case 6:
        *pValid = 1;
        return ParseDifficulty(szValue);
    case 8:
    {
        *pValid = 1;
        D2DataTables* pTables = DATATBLS_GetDataTables(nVersion);
        if (!pTables->pLinker1460)
            return -1;
        return sub_00000001407622C0(pTables->pLinker1460, szValue);
    }
    }
    return -1;
}
