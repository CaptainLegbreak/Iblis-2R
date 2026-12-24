struct CommandPayload
{
    unsigned long long nFirst;
    unsigned long long nSecond;
};

struct CommandHeader
{
    int nType;
    int nSize;
    CommandPayload tPayload;
};

struct Arena_1409C7D30
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x00000001409C7D30
};

// 0x00000001409D9530
void sub_00000001409D9530(char* pThis, const CommandPayload* pPayload)
{
    CommandHeader* pCommand = (CommandHeader*)((Arena_1409C7D30*)(pThis + 0x40))->Allocate(sizeof(CommandHeader), 8);
    pCommand->nType = 0x25;
    pCommand->nSize = sizeof(CommandHeader);
    pCommand->tPayload = *pPayload;
}
