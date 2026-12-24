struct sub_00000001409D9690_Entry
{
    unsigned char nKind;
    int nValue;
    unsigned char aData[0x10];
};

struct sub_00000001409D9690_Target
{
    unsigned char aUnknown00[0xC];
    unsigned int nCount;
    unsigned char aUnknown10[0x10];
    sub_00000001409D9690_Entry* pEntries;
};

struct sub_00000001409D9690_Command
{
    int nType;
    int nSize;
    sub_00000001409D9690_Target* pTarget;
};

struct sub_00000001409D9690_EntryCommand
{
    int nType;
    int nSize;
    unsigned char nKind;
    int nValue;
    int nCount;
    const void* pData;
};

struct sub_00000001409D9690_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0x98 - 0x40];
    sub_00000001409D9690_Target* pCurrent;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9690
void sub_00000001409D9690(sub_00000001409D9690_Object* pObject, sub_00000001409D9690_Target* pTarget)
{
    pObject->pCurrent = pTarget;
    sub_00000001409D9690_Command* pCommand = static_cast<sub_00000001409D9690_Command*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x10, 8));
    pCommand->pTarget = pTarget;
    pCommand->nType = 0x2E;
    pCommand->nSize = 0x10;
    for (sub_00000001409D9690_Entry* pEntry = pTarget->pEntries, *pEnd = pEntry + pTarget->nCount; pEntry != pEnd; ++pEntry)
    {
        sub_00000001409D9690_EntryCommand* pEntryCommand = static_cast<sub_00000001409D9690_EntryCommand*>(((Arena_1409C7D30*)(pObject->aBuffer))->Allocate(0x20, 8));
        pEntryCommand->nType = 0x1C;
        pEntryCommand->nSize = 0x20;
        pEntryCommand->nKind = pEntry->nKind;
        pEntryCommand->nValue = pEntry->nValue;
        pEntryCommand->nCount = 1;
        pEntryCommand->pData = pEntry->aData;
    }
}
