struct Arena_140A4BBD0
{
    void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
    char _unk[0x50];
};

struct Entry_140A4BBD0
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    int nValue;             // 0x08
    int _unk0C[2];          // 0x0C
};

struct Table_140A4BBD0
{
    void* _unk00[2];                    // 0x00
    const unsigned char* pIndices;      // 0x10
    const Entry_140A4BBD0* pEntries;    // 0x18
};

struct Command_140A4BBD0
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nValue;             // 0x0C
    void* pData;            // 0x10
    int nArg;               // 0x18
    int nExtra;             // 0x1C
};

struct Recorder_140A4BBD0
{
    char _unk00[0x40];
    Arena_140A4BBD0 tArena;             // 0x40
    Table_140A4BBD0* pTable;            // 0x90
};

// 0x0000000140A4BBD0
void sub_0000000140A4BBD0(Recorder_140A4BBD0* pThis, unsigned int nId, void* pData, int nArg, int nExtra)
{
    Table_140A4BBD0* pTable = pThis->pTable;
    const Entry_140A4BBD0* pEntry = &pTable->pEntries[pTable->pIndices[nId]];
    int nType = pEntry->nType;
    Command_140A4BBD0* pCommand = static_cast<Command_140A4BBD0*>(pThis->tArena.Allocate(sizeof(Command_140A4BBD0), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(Command_140A4BBD0);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pData = pData;
    pCommand->nArg = nArg;
    pCommand->nExtra = nExtra;
}
