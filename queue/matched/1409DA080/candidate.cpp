struct sub_00000001409DA080_Entry
{
    int nType;
    unsigned char nFlags;
    unsigned char aPad05[3];
    int nValue;
    unsigned char aPad0C[8];
};

struct sub_00000001409DA080_Table
{
    unsigned char aUnknown00[0x10];
    unsigned char* pIndices;
    sub_00000001409DA080_Entry* pEntries;
};

struct sub_00000001409DA080_Args
{
    unsigned char aUnknown00[8];
    void* pTarget;
    int nArg10;
    int nArg14;
};

struct sub_00000001409DA080_Command
{
    int nType;
    int nSize;
    unsigned char nFlags;
    unsigned char aPad09[3];
    int nValue;
    void* pTarget;
    int nArg18;
    int nArg1C;
};

struct Arena_1409DA080
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct sub_00000001409DA080_Object
{
    unsigned char aUnknown00[0x20];
    Arena_1409DA080 tArena;     // +0x20
    unsigned char aUnknown21[0x57];
    sub_00000001409DA080_Table* pTable;   // +0x78
};

// 0x00000001409DA080
void sub_00000001409DA080(sub_00000001409DA080_Object* pObject, unsigned int nIndex, const sub_00000001409DA080_Args* pArgs)
{
    sub_00000001409DA080_Table* pTable = pObject->pTable;
    const sub_00000001409DA080_Entry* pEntry = &pTable->pEntries[pTable->pIndices[nIndex]];
    int nType = pEntry->nType;
    sub_00000001409DA080_Command* pCommand = static_cast<sub_00000001409DA080_Command*>(pObject->tArena.Allocate(sizeof(sub_00000001409DA080_Command), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(sub_00000001409DA080_Command);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pTarget = pArgs->pTarget;
    pCommand->nArg18 = pArgs->nArg10;
    pCommand->nArg1C = pArgs->nArg14;
}
