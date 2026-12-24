struct Value_1409D8B00
{
    unsigned long long aWords[2];
};

struct Record_1409D8B00
{
    int nType;              // 0x00
    int nSize;              // 0x04
    void* pOwner;           // 0x08
    Value_1409D8B00 tValue;        // 0x10
};

struct Source_1409D8B00
{
    char pad0[0x10];
    void* pOwner;           // 0x10
};

struct Arena_1409D8B00
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Writer_1409D8B00
{
    char pad0[0x40];
    Arena_1409D8B00 tArena;   // 0x40
};

// 0x00000001409D8B00
void sub_00000001409D8B00(Writer_1409D8B00* pWriter, Source_1409D8B00* pSource, const Value_1409D8B00* pValue)
{
    Record_1409D8B00* pRecord = (Record_1409D8B00*)pWriter->tArena.Allocate(sizeof(Record_1409D8B00), 8);
    pRecord->nType = 7;
    pRecord->nSize = sizeof(Record_1409D8B00);
    pRecord->pOwner = pSource->pOwner;
    pRecord->tValue = *pValue;
}
