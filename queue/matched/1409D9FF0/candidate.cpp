struct Op_1409D9FF0
{
    int nType;                      // 0x00
    unsigned char nKind;            // 0x04
    int nValue;                     // 0x08
    unsigned char aUnknown0C[0x08];
};

struct Table_1409D9FF0
{
    unsigned char aUnknown00[0x10];
    const unsigned char* pIndex;    // 0x10
    Op_1409D9FF0* pOps;             // 0x18
};

struct Command_1409D9FF0
{
    int nType;                      // 0x00
    int nSize;                      // 0x04
    unsigned char nKind;            // 0x08
    int nValue;                     // 0x0C
    const void* pData;              // 0x10
    int nArgA;                      // 0x18
    int nArgB;                      // 0x1C
};

struct Arena_1409DA4C0
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
    unsigned char aData[0x58];
};

struct Object_1409D9FF0
{
    unsigned char aUnknown00[0x20];
    Arena_1409DA4C0 tArena;         // 0x20
    Table_1409D9FF0* pCurrent;      // 0x78
};


// Appends a 0x20-byte command for operation nOp of the current table, with its data and two arguments.
// 0x00000001409D9FF0
Command_1409D9FF0* sub_00000001409D9FF0(Object_1409D9FF0* pObject, unsigned int nOp, const void* pData, int nArgA, int nArgB)
{
    Table_1409D9FF0* pTable = pObject->pCurrent;
    Op_1409D9FF0* pOp = &pTable->pOps[pTable->pIndex[nOp]];
    int nType = pOp->nType;
    Command_1409D9FF0* pCommand = static_cast<Command_1409D9FF0*>(pObject->tArena.Allocate(0x20, 8));
    pCommand->nType = nType;
    pCommand->nSize = 0x20;
    pCommand->nKind = pOp->nKind;
    pCommand->nValue = pOp->nValue;
    pCommand->pData = pData;
    pCommand->nArgA = nArgA;
    pCommand->nArgB = nArgB;
    return pCommand;
}
