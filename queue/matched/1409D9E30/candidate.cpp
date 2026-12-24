struct sub_00000001409D9E30_Entry
{
    unsigned char nKind;
    int nValue;
    unsigned char aData[0x10];
};

struct sub_00000001409D9E30_Target
{
    unsigned char aUnknown00[0xC];
    unsigned int nCount;
    unsigned char aUnknown10[0x10];
    sub_00000001409D9E30_Entry* pEntries;
};

struct sub_00000001409D9E30_Command
{
    int nType;
    int nSize;
    sub_00000001409D9E30_Target* pTarget;
};

struct sub_00000001409D9E30_EntryCommand
{
    int nType;
    int nSize;
    unsigned char nKind;
    int nValue;
    int nCount;
    const void* pData;
};

struct sub_00000001409D9E30_Object
{
    unsigned char aUnknown00[0x20];
    unsigned char aBuffer[0x78 - 0x20];
    sub_00000001409D9E30_Target* pCurrent;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9E30
void sub_00000001409D9E30(sub_00000001409D9E30_Object* pObject, sub_00000001409D9E30_Target* pTarget)
{
    pObject->pCurrent = pTarget;
    sub_00000001409D9E30_Command* pCommand = static_cast<sub_00000001409D9E30_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x10, 8));
    pCommand->pTarget = pTarget;
    pCommand->nType = 0x2E;
    pCommand->nSize = 0x10;
    for (sub_00000001409D9E30_Entry* pEntry = pTarget->pEntries, *pEnd = pEntry + pTarget->nCount; pEntry != pEnd; ++pEntry)
    {
        sub_00000001409D9E30_EntryCommand* pEntryCommand = static_cast<sub_00000001409D9E30_EntryCommand*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x20, 8));
        pEntryCommand->nType = 0x1C;
        pEntryCommand->nSize = 0x20;
        pEntryCommand->nKind = pEntry->nKind;
        pEntryCommand->nValue = pEntry->nValue;
        pEntryCommand->nCount = 1;
        pEntryCommand->pData = pEntry->aData;
    }
}
