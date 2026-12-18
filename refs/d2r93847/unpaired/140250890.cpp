struct sub_0000000140250890_Test
{
    void* pVTable;                                   // +0x00
    void* pGame;                                     // +0x08
    int nValue;                                      // +0x10
};

void sub_00000001402D2D80(void* pGame, int nValue, void* pArg1, void* pArg2);   // 0x00000001402D2D80
void sub_00000001402D3900(void* pGame);   // 0x00000001402D3900

// 0x0000000140250890
void sub_0000000140250890(sub_0000000140250890_Test* pTest)
{
    sub_00000001402D2D80(pTest->pGame, pTest->nValue, nullptr, nullptr);
    sub_00000001402D3900(pTest->pGame);
}
