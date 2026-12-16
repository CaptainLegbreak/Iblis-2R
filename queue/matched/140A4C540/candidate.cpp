struct Arena_140A4C540
{
    void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
    char _unk[0x50];
};

struct Entry_140A4C540
{
    int nType;              // 0x00
    unsigned char nFlags;   // 0x04
    int nValue;             // 0x08
    int _unk0C[2];          // 0x0C
};

struct Table_140A4C540
{
    void* _unk00[2];                    // 0x00
    const unsigned char* pIndices;      // 0x10
    const Entry_140A4C540* pEntries;    // 0x18
};

struct Command_140A4C540
{
    int nType;              // 0x00
    int nSize;              // 0x04
    unsigned char nFlags;   // 0x08
    int nValue;             // 0x0C
    void* pData;            // 0x10
    int nArg;               // 0x18
    int nExtra;             // 0x1C
};

struct Recorder_140A4C540
{
    char _unk00[0x40];
    Arena_140A4C540 tArena;             // 0x40
    void* _unk90;                       // 0x90
    Table_140A4C540* pTable;            // 0x98
};

// 0x0000000140A4C540
void sub_0000000140A4C540(Recorder_140A4C540* pThis, unsigned int nId, void* pData, int nArg, int nExtra)
{
    Table_140A4C540* pTable = pThis->pTable;
    const Entry_140A4C540* pEntry = &pTable->pEntries[pTable->pIndices[nId]];
    int nType = pEntry->nType;
    Command_140A4C540* pCommand = static_cast<Command_140A4C540*>(pThis->tArena.Allocate(sizeof(Command_140A4C540), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(Command_140A4C540);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pData = pData;
    pCommand->nArg = nArg;
    pCommand->nExtra = nExtra;
}
