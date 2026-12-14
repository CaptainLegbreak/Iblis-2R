struct Arena_140A4B7F0
{
    void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct Format_140A4D590
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    char pad5[3];
    int nCount;             // 0x08
    char padC[8];
};

struct Table_140A4D590
{
    char pad0[0x10];
    unsigned char* pIndices;        // 0x10
    Format_140A4D590* pFormats;     // 0x18
};

struct Record_140A4D590
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nCount;             // 0x0C
    void* pData;            // 0x10
    int nValue;             // 0x18
    int nExtra;             // 0x1C
};

struct Writer_140A4D590
{
    char pad0[0x20];
    Arena_140A4B7F0 tArena;         // 0x20
    char pad21[0x70 - 0x21];
    Table_140A4D590* pTable;        // 0x70
};

// Records a command for slot nSlot: its format's type, flags and count from the table, then the data and values.
// 0x0000000140A4D590
Record_140A4D590* sub_0000000140A4D590(Writer_140A4D590* pWriter, unsigned int nSlot, void* pData, int nValue, int nExtra)
{
    Table_140A4D590* pTable = pWriter->pTable;
    const Format_140A4D590* pFormat = &pTable->pFormats[pTable->pIndices[nSlot]];
    int nType = pFormat->nType;
    Record_140A4D590* pRecord = (Record_140A4D590*)pWriter->tArena.Allocate(sizeof(Record_140A4D590), 8);
    pRecord->nType = nType;
    pRecord->nSize = sizeof(Record_140A4D590);
    pRecord->nFlags = pFormat->nFlags;
    pRecord->nCount = pFormat->nCount;
    pRecord->pData = pData;
    pRecord->nValue = nValue;
    pRecord->nExtra = nExtra;
    return pRecord;
}
