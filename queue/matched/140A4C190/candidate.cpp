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

struct Arena_140A3AA20
{
    void* Allocate(unsigned int nSize, unsigned int nAlign);   // 0x0000000140A3AA20
};

// 0x0000000140A4C190
void sub_0000000140A4C190(char* pThis, const CommandPayload* pPayload)
{
    CommandHeader* pCommand = (CommandHeader*)((Arena_140A3AA20*)(pThis + 0x40))->Allocate(sizeof(CommandHeader), 8);
    pCommand->nType = 0x2C;
    pCommand->nSize = sizeof(CommandHeader);
    pCommand->tPayload = *pPayload;
}
