struct D2GlobalStateStrc;

struct Record_140894050
{
    char pad_0000[0x20];            // 0x00
    void* pValue;                   // 0x20
    char pad_0028[0xB0];            // 0x28
};

struct Pool_140539740
{
    char pad_0000[0x8];             // 0x00
    unsigned int** ppPages;         // 0x08
    char pad_0010[0x28];            // 0x10
    Record_140894050* pRecords;          // 0x38
};

struct Registry_140539740
{
    Pool_140539740& Assure();   // 0x0000000140539740
};
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs other units call it only for its side effects and declare it void(); this caller uses the returned state pointer
void sub_0000000140864DC0(void* pList, void* pValue);   // 0x0000000140864DC0

// 0x0000000140894050
void sub_0000000140894050(void* pContext, unsigned int nId)
{
    Pool_140539740* pTable = (&((Registry_140539740*)pContext)->Assure());
    Record_140894050* pRecord = &pTable->pRecords[pTable->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_0000000140864DC0((char*)sub_00000001407EA880() + 0x25F78, pRecord->pValue);
}
