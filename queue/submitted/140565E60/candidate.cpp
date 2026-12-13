struct sub_0000000140565E60_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                           // 0xD8
};

struct sub_0000000140565E60_Event
{
    int nType;                              // 0x00
    void* pUnkD8;                           // 0x08
    sub_0000000140565E60_Unit* pUnit;       // 0x10
    bool bFlag;                             // 0x18
    void* aUnk20[12];
};

struct sub_0000000140565E60_Args
{
    sub_0000000140565E60_Unit* pUnit;       // 0x00
    bool bFlag;                             // 0x08
};

void sub_000000014057BDF0(void* pQueue, sub_0000000140565E60_Event* pEvent);   // 0x000000014057BDF0
// iblis: differs this event type carries a bool at +0x18 where 0x140565F30's carries an int

// 0x0000000140565E60
void sub_0000000140565E60(char* pThis, sub_0000000140565E60_Args* pArgs)
{
    sub_0000000140565E60_Event tEvent;
    tEvent.pUnit = pArgs->pUnit;
    tEvent.nType = 0xE;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    tEvent.bFlag = pArgs->bFlag;
    sub_000000014057BDF0(pThis + 0x1010, &tEvent);
}
