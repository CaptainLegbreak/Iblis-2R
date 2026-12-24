struct sub_00000001404F7410_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                           // 0xD8
};

struct sub_00000001404F7410_Event
{
    int nType;                              // 0x00
    void* pUnkD8;                           // 0x08
    sub_00000001404F7410_Unit* pUnit;       // 0x10
    bool bFlag;                             // 0x18
    void* aUnk20[12];
};

struct sub_00000001404F7410_Args
{
    sub_00000001404F7410_Unit* pUnit;       // 0x00
    bool bFlag;                             // 0x08
};

void sub_000000014050D3E0(void* pQueue, sub_00000001404F7410_Event* pEvent);   // 0x000000014050D3E0
// iblis: differs this event type carries a bool at +0x18 where 0x1404F74E0's carries an int

// 0x00000001404F7410
void sub_00000001404F7410(char* pThis, sub_00000001404F7410_Args* pArgs)
{
    sub_00000001404F7410_Event tEvent;
    tEvent.pUnit = pArgs->pUnit;
    tEvent.nType = 0xE;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    tEvent.bFlag = pArgs->bFlag;
    sub_000000014050D3E0(pThis + 0x1010, &tEvent);
}
