struct sub_0000000140567D10_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_0000000140567D10_Target
{
    char unk0x00[0xA8];
    int nId;   // +0xA8
};

struct sub_0000000140567D10_Source
{
    sub_0000000140567D10_Unit* pUnit;       // +0x00
    sub_0000000140567D10_Target* pTarget;   // +0x08
};

struct sub_0000000140567D10_Event
{
    int nType;                                // +0x00
    void* pData;                              // +0x08
    sub_0000000140567D10_Unit* pUnit;         // +0x10
    sub_0000000140567D10_Target* pTarget;     // +0x18
    int nTargetId;                            // +0x20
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

    sub_0000000140567D10_Event() {}
};

struct sub_0000000140567D10_Dispatcher
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

void sub_000000014057BDF0(void* pQueue, sub_0000000140567D10_Event* pEvent);   // 0x000000014057BDF0
// iblis: differs the event layout for this event type

// 0x0000000140567D10
void sub_0000000140567D10(sub_0000000140567D10_Dispatcher* pDispatcher, sub_0000000140567D10_Source* pSource)
{
    sub_0000000140567D10_Event tEvent;
    tEvent.pUnit = pSource->pUnit;
    tEvent.nType = 10;
    tEvent.pData = pSource->pUnit->pData;
    tEvent.pTarget = pSource->pTarget;
    tEvent.nTargetId = pSource->pTarget->nId;
    sub_000000014057BDF0(pDispatcher->aQueue, &tEvent);
}
