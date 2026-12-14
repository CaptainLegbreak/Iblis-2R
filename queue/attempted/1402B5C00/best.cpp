// Finds the record with the given id and flag (100 when bFlag is set) in the table of type nType (1..3).
#include "D2Assert.h"

struct Record_1402B5C00
{
    unsigned short wFlag;                   // 0x00
    char unk0x02[0x08 - 0x02];
    int nId;                                // 0x08
    char unk0x0C[0x150 - 0x0C];
};

struct Table_1402B5C00
{
    char unk0x000[0x558];
    Record_1402B5C00* pRecords;             // 0x558
    long long nRecords;                     // 0x560
};

struct Slot_1402B5C00
{
    Table_1402B5C00* pTable;
    void* pUnk;
};
extern Slot_1402B5C00 g_0000000141E14C40[];   // 0x0000000141E14C40

// 0x00000001402B5C00
Record_1402B5C00* sub_00000001402B5C00(unsigned char nType, int bFlag, int nId)
{
    D2_ASSERT((unsigned char)(nType - 1) <= 2);

    unsigned short wFlag = bFlag ? 100 : 0;
    Table_1402B5C00* pTable = g_0000000141E14C40[nType].pTable;
    Record_1402B5C00* pEnd = pTable->pRecords + pTable->nRecords;
    for (Record_1402B5C00* p = pTable->pRecords; p != pEnd; ++p)
    {
        if (p->nId == nId && p->wFlag == wFlag)
            return p;
    }
    return nullptr;
}
