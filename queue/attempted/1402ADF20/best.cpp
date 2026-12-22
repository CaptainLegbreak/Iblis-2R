#include "D2Assert.h"
#include <string.h>

struct Table_1407D2F30;
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30
struct NameTable_1407D3200;
int sub_00000001407D3200(NameTable_1407D3200* pThis, const char* szName);   // 0x00000001407D3200

struct D2DataTablesStrc
{
    char unk0000[0xB8];
    Table_1407D2F30* pCodes;            // 0x0B8
    char unk00C0[0x11A8 - 0xC0];
    NameTable_1407D3200* pNames;        // 0x11A8
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;      // 0x00
    void* pUnused;                      // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

struct Record_1402ADF20
{
    char unk000[0x1C4];
    short aBase[8];                     // 0x1C4
    char aKind[8];                      // 0x1D4
    short aIndex[8];                    // 0x1DC
};

__forceinline D2DataTablesStrc* GetTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

// 0x00000001402ADF20
void sub_00000001402ADF20(unsigned char nVersion, const char* szName, Record_1402ADF20* pRecord, int nSlot)
{
    if (!pRecord || (unsigned int)nSlot > 7)
        return;
    D2DataTablesStrc* pTables = GetTables(nVersion);
    pRecord->aKind[nSlot] = 0;
    pRecord->aIndex[nSlot] = -1;
    if (pRecord->aBase[nSlot] < 0 || !szName)
        return;
    if (strlen(szName) <= 3)
    {
        char aBuffer[4];
        unsigned long long nFull = strlen(szName);
        unsigned long long nLength = nFull < 3 ? nFull : 3;
        memcpy(aBuffer, szName, nLength);
        *(aBuffer + nLength) = 0;
        const char* s = aBuffer;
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
        unsigned int nKey;
        memcpy(&nKey, code, 4);
        char nKind = (char)sub_00000001407D2F30(pTables->pCodes, nKey);
        pRecord->aKind[nSlot] = nKind;
        if (nKind >= 0 && nKind != 14)
            return;
    }
    pRecord->aKind[nSlot] = 14;
    pRecord->aIndex[nSlot] = (short)sub_00000001407D3200(pTables->pNames, szName);
}
