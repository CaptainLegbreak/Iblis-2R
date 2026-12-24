struct Arena_1409D8B00
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct Format_1409DA8A0
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    char pad5[3];
    int nCount;             // 0x08
    char padC[8];
};

struct Table_1409DA8A0
{
    char pad0[0x10];
    unsigned char* pIndices;        // 0x10
    Format_1409DA8A0* pFormats;     // 0x18
};

struct Record_1409DA8A0
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nCount;             // 0x0C
    void* pData;            // 0x10
    int nValue;             // 0x18
    int nExtra;             // 0x1C
};

struct Writer_1409DA8A0
{
    char pad0[0x20];
    Arena_1409D8B00 tArena;         // 0x20
    char pad21[0x70 - 0x21];
    Table_1409DA8A0* pTable;        // 0x70
};

// Records a command for slot nSlot: its format's type, flags and count from the table, then the data and values.
// 0x00000001409DA8A0
Record_1409DA8A0* sub_00000001409DA8A0(Writer_1409DA8A0* pWriter, unsigned int nSlot, void* pData, int nValue, int nExtra)
{
    Table_1409DA8A0* pTable = pWriter->pTable;
    const Format_1409DA8A0* pFormat = &pTable->pFormats[pTable->pIndices[nSlot]];
    int nType = pFormat->nType;
    Record_1409DA8A0* pRecord = (Record_1409DA8A0*)pWriter->tArena.Allocate(sizeof(Record_1409DA8A0), 8);
    pRecord->nType = nType;
    pRecord->nSize = sizeof(Record_1409DA8A0);
    pRecord->nFlags = pFormat->nFlags;
    pRecord->nCount = pFormat->nCount;
    pRecord->pData = pData;
    pRecord->nValue = nValue;
    pRecord->nExtra = nExtra;
    return pRecord;
}
