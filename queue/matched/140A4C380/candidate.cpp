struct sub_0000000140A4C380_Entry
{
    unsigned char nKind;
    int nValue;
    unsigned char aData[0x10];
};

struct sub_0000000140A4C380_Target
{
    unsigned char aUnknown00[0xC];
    unsigned int nCount;
    unsigned char aUnknown10[0x10];
    sub_0000000140A4C380_Entry* pEntries;
};

struct sub_0000000140A4C380_Command
{
    int nType;
    int nSize;
    sub_0000000140A4C380_Target* pTarget;
};

struct sub_0000000140A4C380_EntryCommand
{
    int nType;
    int nSize;
    unsigned char nKind;
    int nValue;
    int nCount;
    const void* pData;
};

struct sub_0000000140A4C380_Object
{
    unsigned char aUnknown00[0x40];
    unsigned char aBuffer[0x98 - 0x40];
    sub_0000000140A4C380_Target* pCurrent;
};

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C380
void sub_0000000140A4C380(sub_0000000140A4C380_Object* pObject, sub_0000000140A4C380_Target* pTarget)
{
    pObject->pCurrent = pTarget;
    sub_0000000140A4C380_Command* pCommand = static_cast<sub_0000000140A4C380_Command*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x10, 8));
    pCommand->pTarget = pTarget;
    pCommand->nType = 0x2E;
    pCommand->nSize = 0x10;
    for (sub_0000000140A4C380_Entry* pEntry = pTarget->pEntries, *pEnd = pEntry + pTarget->nCount; pEntry != pEnd; ++pEntry)
    {
        sub_0000000140A4C380_EntryCommand* pEntryCommand = static_cast<sub_0000000140A4C380_EntryCommand*>(((Arena_140A3AA20*)(pObject->aBuffer))->Allocate(0x20, 8));
        pEntryCommand->nType = 0x1C;
        pEntryCommand->nSize = 0x20;
        pEntryCommand->nKind = pEntry->nKind;
        pEntryCommand->nValue = pEntry->nValue;
        pEntryCommand->nCount = 1;
        pEntryCommand->pData = pEntry->aData;
    }
}
