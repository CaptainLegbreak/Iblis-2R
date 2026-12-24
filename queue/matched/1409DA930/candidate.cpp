struct sub_00000001409DA930_Entry
{
    int nType;
    unsigned char nFlags;
    unsigned char aPad05[3];
    int nValue;
    unsigned char aPad0C[8];
};

struct sub_00000001409DA930_Table
{
    unsigned char aUnknown00[0x10];
    unsigned char* pIndices;
    sub_00000001409DA930_Entry* pEntries;
};

struct sub_00000001409DA930_Args
{
    unsigned char aUnknown00[8];
    void* pTarget;
    int nArg10;
    int nArg14;
};

struct sub_00000001409DA930_Command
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

struct Arena_1409DA930
{
    void* Allocate(int nSize, int nAlignment);   // 0x00000001409C7D30
};

struct sub_00000001409DA930_Object
{
    unsigned char aUnknown00[0x20];
    Arena_1409DA930 tArena;     // +0x20
    unsigned char aUnknown21[0x4F];
    sub_00000001409DA930_Table* pTable;   // +0x70
};

// 0x00000001409DA930
void sub_00000001409DA930(sub_00000001409DA930_Object* pObject, unsigned int nIndex, const sub_00000001409DA930_Args* pArgs)
{
    sub_00000001409DA930_Table* pTable = pObject->pTable;
    const sub_00000001409DA930_Entry* pEntry = &pTable->pEntries[pTable->pIndices[nIndex]];
    int nType = pEntry->nType;
    sub_00000001409DA930_Command* pCommand = static_cast<sub_00000001409DA930_Command*>(pObject->tArena.Allocate(sizeof(sub_00000001409DA930_Command), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(sub_00000001409DA930_Command);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pTarget = pArgs->pTarget;
    pCommand->nArg18 = pArgs->nArg10;
    pCommand->nArg1C = pArgs->nArg14;
}
