struct sub_0000000140A4D620_Entry
{
    int nType;
    unsigned char nFlags;
    unsigned char aPad05[3];
    int nValue;
    unsigned char aPad0C[8];
};

struct sub_0000000140A4D620_Table
{
    unsigned char aUnknown00[0x10];
    unsigned char* pIndices;
    sub_0000000140A4D620_Entry* pEntries;
};

struct sub_0000000140A4D620_Args
{
    unsigned char aUnknown00[8];
    void* pTarget;
    int nArg10;
    int nArg14;
};

struct sub_0000000140A4D620_Command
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

struct Arena_140A4D620
{
    void* Allocate(int nSize, int nAlignment);   // 0x0000000140A3AA20
};

struct sub_0000000140A4D620_Object
{
    unsigned char aUnknown00[0x20];
    Arena_140A4D620 tArena;     // +0x20
    unsigned char aUnknown21[0x4F];
    sub_0000000140A4D620_Table* pTable;   // +0x70
};

// 0x0000000140A4D620
void sub_0000000140A4D620(sub_0000000140A4D620_Object* pObject, unsigned int nIndex, const sub_0000000140A4D620_Args* pArgs)
{
    sub_0000000140A4D620_Table* pTable = pObject->pTable;
    const sub_0000000140A4D620_Entry* pEntry = &pTable->pEntries[pTable->pIndices[nIndex]];
    int nType = pEntry->nType;
    sub_0000000140A4D620_Command* pCommand = static_cast<sub_0000000140A4D620_Command*>(pObject->tArena.Allocate(sizeof(sub_0000000140A4D620_Command), 8));
    pCommand->nType = nType;
    pCommand->nSize = sizeof(sub_0000000140A4D620_Command);
    pCommand->nFlags = pEntry->nFlags;
    pCommand->nValue = pEntry->nValue;
    pCommand->pTarget = pArgs->pTarget;
    pCommand->nArg18 = pArgs->nArg10;
    pCommand->nArg1C = pArgs->nArg14;
}
