struct sub_0000000140565EF0_Event
{
    int nType;                              // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    void* aUnk20[12];
};

// 0x000000014057BDF0
void sub_000000014057BDF0(void* pQueue, sub_0000000140565EF0_Event* pEvent);

// 0x0000000140565EF0
void sub_0000000140565EF0(char* pThis, void** ppValue)
{
    sub_0000000140565EF0_Event tEvent;
    tEvent.nType = 0x10;
    tEvent.pUnk10 = nullptr;
    tEvent.pUnk08 = nullptr;
    tEvent.pUnk18 = *ppValue;
    sub_000000014057BDF0(pThis + 0x1010, &tEvent);
}
