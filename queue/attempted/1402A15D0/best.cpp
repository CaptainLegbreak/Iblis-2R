#include "D2Assert.h"
struct D2DataTablesStrc;
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;
    void* pUnused08;
};
// iblis: differs each slot is 0x10 bytes (the index is scaled by 16)
extern D2DataTablesSlotStrc g_0000000141E14C40[4];   // 0x0000000141E14C40
struct Record1402A15D0
{
    int n00;                        // 0x00
    int nId;                        // 0x04
    char data[0x1AC - 0x08];
};
struct Tables1402A15D0
{
    char _unk0x00[0x14D8];
    Record1402A15D0* pRecords;      // 0x14D8
    unsigned long long nRecords;    // 0x14E0

    Record1402A15D0* begin() { return pRecords; }
    Record1402A15D0* end() { return pRecords + nRecords; }
};

inline Record1402A15D0* FindById1402A15D0(Record1402A15D0* pFirst, Record1402A15D0* pLast, int nId)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nId == nId)
            return pFirst;
    }
    return pLast;
}

// Finds the record whose id is nId in slot nSlot's table, or null when there is none.
// 0x00000001402A15D0
Record1402A15D0* sub_00000001402A15D0(unsigned char nSlot, int nId)
{
    D2_ASSERT(nSlot >= 1 && nSlot <= 3);
    Tables1402A15D0* pTables = (Tables1402A15D0*)g_0000000141E14C40[nSlot].pDataTables;
    Record1402A15D0* p = FindById1402A15D0(pTables->begin(), pTables->end(), nId);
    return p != pTables->end() ? p : 0;
}
