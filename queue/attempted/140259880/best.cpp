#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused08; };
extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0
struct Record1402A15D0 { int n00; int nId; char data[0x1AC - 0x08]; };
struct Tables140259880
{
    char _unk0x00[0x14D8];
    Record1402A15D0* pRecords;
    unsigned long long nRecords;
    Record1402A15D0* begin() { return pRecords; }
    Record1402A15D0* end() { return pRecords + nRecords; }
};
// 0x0000000140259880
Record1402A15D0* sub_0000000140259880(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables140259880* pTables = (Tables140259880*)g_0000000141D259C0[nSlot].pDataTables;
    Record1402A15D0* p = pTables->begin();
    Record1402A15D0* pEnd = pTables->end();
    for (; p != pEnd; ++p)
    {
        if (p->nId == nId)
            break;
    }
    return p != pTables->end() ? p : 0;
}
