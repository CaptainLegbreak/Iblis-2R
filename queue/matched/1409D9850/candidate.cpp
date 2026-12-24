struct Arena_1409D9850
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
    char _unk[0x50];
};

struct Entry_1409D9850
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    int nValue;             // 0x08
    int _unk0C[2];          // 0x0C
};

struct Table_1409D9850
{
    void* _unk00[2];                    // 0x00
    const unsigned char* pIndices;      // 0x10
    const Entry_1409D9850* pEntries;    // 0x18
};

struct Command_1409D9850
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nValue;             // 0x0C
    void* pData;            // 0x10
    int nArg;               // 0x18
    int nExtra;             // 0x1C
};

struct Recorder_1409D9850
{
    char _unk00[0x40];
    Arena_1409D9850 tArena;             // 0x40
    void* _unk90;                       // 0x90
    Table_1409D9850* pTable;            // 0x98
};

// 0x00000001409D9850
void sub_00000001409D9850(Recorder_1409D9850* pThis, unsigned int nId, void* pData, int nArg, int nExtra)
{
    Table_1409D9850* pTable = pThis->pTable;
    const Entry_1409D9850* pEntry = &pTable->pEntries[pTable->pIndices[nId]];
    int nType = pEntry->nType;
    Command_1409D9850* pCommand = static_cast<Command_1409D9850*>(pThis->tArena.Allocate(sizeof(Command_1409D9850), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(Command_1409D9850);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pData = pData;
    pCommand->nArg = nArg;
    pCommand->nExtra = nExtra;
}
