struct Arena_1409D8EE0
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
    char _unk[0x50];
};

struct Entry_1409D8EE0
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    int nValue;             // 0x08
    int _unk0C[2];          // 0x0C
};

struct Table_1409D8EE0
{
    void* _unk00[2];                    // 0x00
    const unsigned char* pIndices;      // 0x10
    const Entry_1409D8EE0* pEntries;    // 0x18
};

struct Command_1409D8EE0
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nValue;             // 0x0C
    void* pData;            // 0x10
    int nArg;               // 0x18
    int nExtra;             // 0x1C
};

struct Recorder_1409D8EE0
{
    char _unk00[0x40];
    Arena_1409D8EE0 tArena;             // 0x40
    Table_1409D8EE0* pTable;            // 0x90
};

// 0x00000001409D8EE0
void sub_00000001409D8EE0(Recorder_1409D8EE0* pThis, unsigned int nId, void* pData, int nArg, int nExtra)
{
    Table_1409D8EE0* pTable = pThis->pTable;
    const Entry_1409D8EE0* pEntry = &pTable->pEntries[pTable->pIndices[nId]];
    int nType = pEntry->nType;
    Command_1409D8EE0* pCommand = static_cast<Command_1409D8EE0*>(pThis->tArena.Allocate(sizeof(Command_1409D8EE0), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(Command_1409D8EE0);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pData = pData;
    pCommand->nArg = nArg;
    pCommand->nExtra = nExtra;
}
