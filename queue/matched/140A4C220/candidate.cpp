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

void* sub_0000000140A3AA20(void* pBuffer, unsigned int nSize, unsigned int nAlignment);   // 0x0000000140A3AA20

// 0x0000000140A4C220
void sub_0000000140A4C220(char* pThis, const CommandPayload* pPayload)
{
    CommandHeader* pCommand = (CommandHeader*)sub_0000000140A3AA20(pThis + 0x40, sizeof(CommandHeader), 8);
    pCommand->nType = 0x25;
    pCommand->nSize = sizeof(CommandHeader);
    pCommand->tPayload = *pPayload;
}
