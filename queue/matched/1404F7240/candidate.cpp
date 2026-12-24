struct sub_00000001404F7240_Unit
{
    char pad0x00[0xD8];
    void* pUnkD8;                           // 0xD8
};

struct sub_00000001404F7240_Event
{
    int nType;                              // 0x00
    void* pUnkD8;                           // 0x08
    sub_00000001404F7240_Unit* pUnit;           // 0x10
    void* aUnk18[13];
};

// 0x000000014050D3E0
void sub_000000014050D3E0(void* pQueue, sub_00000001404F7240_Event* pEvent);

// 0x00000001404F7240
void sub_00000001404F7240(char* pThis, sub_00000001404F7240_Unit** ppUnit)
{
    sub_00000001404F7240_Event tEvent;
    tEvent.pUnit = *ppUnit;
    tEvent.nType = 7;
    tEvent.pUnkD8 = tEvent.pUnit->pUnkD8;
    sub_000000014050D3E0(pThis + 0x1010, &tEvent);
}
