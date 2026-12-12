struct Value_140A4B7F0
{
    unsigned long long aWords[2];
};

struct Record_140A4B7F0
{
    int nType;              // 0x00
    int nSize;              // 0x04
    void* pOwner;           // 0x08
    Value_140A4B7F0 tValue;        // 0x10
};

struct Source_140A4B7F0
{
    char pad0[0x10];
    void* pOwner;           // 0x10
};

struct Writer_140A4B7F0
{
    char pad0[0x40];
    char tStream[0x8];      // 0x40
};

void* sub_0000000140A3AA20(void* pStream, unsigned int nSize, unsigned int nAlignment);   // 0x0000000140A3AA20

// 0x0000000140A4B7F0
void sub_0000000140A4B7F0(Writer_140A4B7F0* pWriter, Source_140A4B7F0* pSource, const Value_140A4B7F0* pValue)
{
    Record_140A4B7F0* pRecord = (Record_140A4B7F0*)sub_0000000140A3AA20(pWriter->tStream, sizeof(Record_140A4B7F0), 8);
    pRecord->nType = 7;
    pRecord->nSize = sizeof(Record_140A4B7F0);
    pRecord->pOwner = pSource->pOwner;
    pRecord->tValue = *pValue;
}
