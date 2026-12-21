#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused08; };
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record1402A15D0 { int n00; int nId; char data[0x1AC - 0x08]; };
struct Tables1402A15D0
{
    char _unk0x00[0x14D8];
    Record1402A15D0* pRecords;
    unsigned long long nRecords;
    Record1402A15D0* begin() { return pRecords; }
    Record1402A15D0* end() { return pRecords + nRecords; }
};
// 0x00000001402A15D0
Record1402A15D0* sub_00000001402A15D0(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables1402A15D0* pTables = (Tables1402A15D0*)g_0000000141E14C40[nSlot].pDataTables;
    Record1402A15D0* p = pTables->begin();
    Record1402A15D0* pEnd = pTables->end();
    for (; p != pEnd; ++p)
    {
        if (p->nId == nId)
            break;
    }
    return p != pTables->end() ? p : 0;
}
