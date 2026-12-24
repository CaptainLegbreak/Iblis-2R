struct D2GlobalStateStrc;

struct Record_1408940A0
{
    char pad_0000[0x20];            // 0x00
    void* pValue;                   // 0x20
    char pad_0028[0xB8];            // 0x28
};

struct Pool_140539950
{
    char pad_0000[0x8];             // 0x00
    unsigned int** ppPages;         // 0x08
    char pad_0010[0x28];            // 0x10
    Record_1408940A0* pRecords;          // 0x38
};

struct Registry_140539950
{
    Pool_140539950& Assure();   // 0x0000000140539950
};
D2GlobalStateStrc* sub_00000001407EA880();   // 0x00000001407EA880
// iblis: differs other units call it only for its side effects and declare it void(); this caller uses the returned state pointer
void sub_0000000140864DC0(void* pList, void* pValue);   // 0x0000000140864DC0

// 0x00000001408940A0
void sub_00000001408940A0(void* pContext, unsigned int nId)
{
    Pool_140539950* pTable = (&((Registry_140539950*)pContext)->Assure());
    Record_1408940A0* pRecord = &pTable->pRecords[pTable->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
    sub_0000000140864DC0((char*)sub_00000001407EA880() + 0x25F78, pRecord->pValue);
}
