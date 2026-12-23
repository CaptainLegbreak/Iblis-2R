struct D2GlobalStateStrc;

struct Record_1409055F0
{
    char pad_0000[0x20];            // 0x00
    void* pValue;                   // 0x20
    char pad_0028[0xB0];            // 0x28
};

struct Pool_1405A8070
{
    char pad_0000[0x8];             // 0x00
    unsigned int** ppPages;         // 0x08
    char pad_0010[0x28];            // 0x10
    Record_1409055F0* pRecords;          // 0x38
};

struct Registry_1405A8070
{
    Pool_1405A8070& Assure();   // 0x00000001405A8070
};
D2GlobalStateStrc* sub_000000014085BA30();   // 0x000000014085BA30
// iblis: differs other units call it only for its side effects and declare it void(); this caller uses the returned state pointer
void sub_00000001408D62C0(void* pList, void* pValue);   // 0x00000001408D62C0

// 0x00000001409055F0
void sub_00000001409055F0(void* pContext, unsigned int nId)
{
    Pool_1405A8070* pTable = (&((Registry_1405A8070*)pContext)->Assure());
    Record_1409055F0* pRecord = &pTable->pRecords[pTable->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_00000001408D62C0((char*)sub_000000014085BA30() + 0x25F78, pRecord->pValue);
}
