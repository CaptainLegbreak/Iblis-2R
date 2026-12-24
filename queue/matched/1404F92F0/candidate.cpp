struct sub_00000001404F92F0_Unit
{
    char unk0x00[0xD8];
    void* pData;   // +0xD8
};

struct sub_00000001404F92F0_Target
{
    char unk0x00[0xA8];
    int nId;   // +0xA8
};

struct sub_00000001404F92F0_Source
{
    sub_00000001404F92F0_Unit* pUnit;       // +0x00
    sub_00000001404F92F0_Target* pTarget;   // +0x08
};

struct sub_00000001404F92F0_Event
{
    int nType;                                // +0x00
    void* pData;                              // +0x08
    sub_00000001404F92F0_Unit* pUnit;         // +0x10
    sub_00000001404F92F0_Target* pTarget;     // +0x18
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

    sub_00000001404F92F0_Event() {}
};

struct sub_00000001404F92F0_Dispatcher
{
    char unk0x00[0x1010];
    char aQueue[0x8];   // +0x1010
};

void sub_000000014050D3E0(void* pQueue, sub_00000001404F92F0_Event* pEvent);   // 0x000000014050D3E0
// iblis: differs the event layout for this event type

// 0x00000001404F92F0
void sub_00000001404F92F0(sub_00000001404F92F0_Dispatcher* pDispatcher, sub_00000001404F92F0_Source* pSource)
{
    sub_00000001404F92F0_Event tEvent;
    tEvent.pUnit = pSource->pUnit;
    tEvent.nType = 10;
    tEvent.pData = pSource->pUnit->pData;
    tEvent.pTarget = pSource->pTarget;
    tEvent.nTargetId = pSource->pTarget->nId;
    sub_000000014050D3E0(pDispatcher->aQueue, &tEvent);
}
