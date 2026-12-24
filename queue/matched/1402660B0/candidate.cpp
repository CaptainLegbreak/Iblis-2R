#include "D2Assert.h"

struct NameTable_1407622C0;
struct D2DataTables_1402660B0
{
    char unk0x0000[0xF70];
    NameTable_1407622C0* pLookupFA8;                   // 0x0F70
    char unk0x0FB0[0x1090 - 0xF78];
    NameTable_1407622C0* pLookup10C8;                  // 0x1090
};
struct D2DataTablesSlotStrc
{
    D2DataTables_1402660B0* pDataTables;
    void* pOther;
};
extern D2DataTablesSlotStrc g_aDataTables[];   // 0x0000000141D259C0
int sub_00000001407622C0(NameTable_1407622C0* pLookup, const char* szText);   // 0x00000001407622C0
// iblis: differs the same parameters, under the types this unit uses
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Reference_1402660B0
{
    unsigned short nType;               // 0x00
    short nId;                          // 0x02
};

// Fills a data table's reference field from text: looks the monster name up in two tables of the given version and stores which
// one had it (2, then 1) with the row number. Type 0 and row -1 without text; logs a name neither table has.
// 0x00000001402660B0
void sub_00000001402660B0(unsigned char nVersion, const char* szText, char* pRecord, int nOffset, void* pUnused, int nLine, void* pUnused2)
{
    if (!pRecord)
        return;
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    D2DataTables_1402660B0* pTables = g_aDataTables[nVersion].pDataTables;
    Reference_1402660B0* pOut = (Reference_1402660B0*)(pRecord + nOffset);
    *(unsigned int*)pOut = 0xFFFF0000;
    if (szText && *szText)
    {
        int nRow = sub_00000001407622C0(pTables->pLookup10C8, szText);
        if (nRow >= 0)
        {
            pOut->nType = 2;
            pOut->nId = nRow;
            return;
        }
        nRow = sub_00000001407622C0(pTables->pLookupFA8, szText);
        if (nRow >= 0)
        {
            pOut->nType = 1;
            pOut->nId = nRow;
            return;
        }
        sub_0000000140B57020("DataTables", 4, "<>", 0, "Unknown monster name %s! Line %d\n", szText, nLine);
    }
}
