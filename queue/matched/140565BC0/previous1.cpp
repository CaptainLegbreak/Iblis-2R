struct sub_0000000140565F30_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_0000000140565BC0_Source
{
    sub_0000000140565F30_Unit* pUnit;   // +0x00
    int nIndex;                         // +0x08
    int nSubIndex;                      // +0x0C
};

struct sub_0000000140565F30_Event
{
    int nType;                           // +0x00
    void* pData;                         // +0x08
    sub_0000000140565F30_Unit* pUnit;    // +0x10
    int nIndex;                          // +0x18
    int nSubIndex;                       // +0x1C
    long long unk0x20;
    long long unk0x28;
    long long unk0x30;
    long long unk0x38;
    long long unk0x40;
    long long unk0x48;
    long long unk0x50;
    long long unk0x58;
    long long unk0x60;
    long long unk0x68;
    long long unk0x70;
    long long unk0x78;

    sub_0000000140565F30_Event() {}
};

struct sub_0000000140565BC0_Dispatcher
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

void sub_000000014057BDF0(void* pQueue, sub_0000000140565F30_Event* pEvent);   // 0x000000014057BDF0

// 0x0000000140565BC0
void sub_0000000140565BC0(sub_0000000140565BC0_Dispatcher* pDispatcher, sub_0000000140565BC0_Source* pSource)
{
    sub_0000000140565F30_Event tEvent;
    tEvent.pUnit = pSource->pUnit;
    tEvent.nType = 4;
    tEvent.pData = pSource->pUnit->pData;
    tEvent.nSubIndex = pSource->nSubIndex;
    tEvent.nIndex = pSource->nIndex;
    sub_000000014057BDF0(pDispatcher->aQueue, &tEvent);
}
