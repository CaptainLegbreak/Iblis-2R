struct Value_1409DA4C0
{
    unsigned long long aWords[2];
};

struct Record_1409DA4C0
{
    int nType;              // 0x00
    int nSize;              // 0x04
    void* pOwner;           // 0x08
    Value_1409DA4C0 tValue;        // 0x10
};

struct Source_1409DA4C0
{
    char pad0[0x10];
    void* pOwner;           // 0x10
};

struct Arena_1409DA4C0
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Writer_1409DA4C0
{
    char pad0[0x20];
    Arena_1409DA4C0 tArena;   // 0x20
};

// 0x00000001409DA4C0
void sub_00000001409DA4C0(Writer_1409DA4C0* pWriter, Source_1409DA4C0* pSource, const Value_1409DA4C0* pValue)
{
    Record_1409DA4C0* pRecord = (Record_1409DA4C0*)pWriter->tArena.Allocate(sizeof(Record_1409DA4C0), 8);
    pRecord->nType = 7;
    pRecord->nSize = sizeof(Record_1409DA4C0);
    pRecord->pOwner = pSource->pOwner;
    pRecord->tValue = *pValue;
}
