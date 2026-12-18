struct sub_00000001402507B0_Test
{
    void* pVTable;                                   // +0x00
    void* pGame;                                     // +0x08
    char _unk0x10[0x20];
    void* pValue;                                    // +0x30
};

void sub_00000001402D2900(void* pGame, void* pValue);   // 0x00000001402D2900
void sub_00000001402D3900(void* pGame);   // 0x00000001402D3900

// 0x00000001402507B0
void sub_00000001402507B0(sub_00000001402507B0_Test* pTest)
{
    sub_00000001402D2900(pTest->pGame, pTest->pValue);
    sub_00000001402D3900(pTest->pGame);
}
