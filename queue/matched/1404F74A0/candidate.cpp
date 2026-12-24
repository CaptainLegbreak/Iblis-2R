struct sub_00000001404F74A0_Event
{
    int nType;                              // 0x00
    void* pUnk08;                           // 0x08
    void* pUnk10;                           // 0x10
    void* pUnk18;                           // 0x18
    void* aUnk20[12];
};

// 0x000000014050D3E0
void sub_000000014050D3E0(void* pQueue, sub_00000001404F74A0_Event* pEvent);

// 0x00000001404F74A0
void sub_00000001404F74A0(char* pThis, void** ppValue)
{
    sub_00000001404F74A0_Event tEvent;
    tEvent.nType = 0x10;
    tEvent.pUnk10 = nullptr;
    tEvent.pUnk08 = nullptr;
    tEvent.pUnk18 = *ppValue;
    sub_000000014050D3E0(pThis + 0x1010, &tEvent);
}
