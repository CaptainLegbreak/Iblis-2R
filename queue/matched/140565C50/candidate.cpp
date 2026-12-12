struct sub_0000000140565C50_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                           // 0xD8
};

struct sub_0000000140565C50_Event
{
    int nType;                              // 0x00
    void* pUnkD8;                           // 0x08
    sub_0000000140565C50_Unit* pUnit;           // 0x10
    void* aUnk18[13];
};

// 0x000000014057BDF0
void sub_000000014057BDF0(void* pQueue, sub_0000000140565C50_Event* pEvent);

// 0x0000000140565C50
void sub_0000000140565C50(char* pThis, sub_0000000140565C50_Unit** ppUnit)
{
    sub_0000000140565C50_Event tEvent;
    tEvent.pUnit = *ppUnit;
    tEvent.nType = 6;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    sub_000000014057BDF0(pThis + 0x1010, &tEvent);
}
