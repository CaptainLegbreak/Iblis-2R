// D2R-only (ProcessGameLoadBVT.cpp): the BVT step's run, as 0x140250890 with both flags set. Written from the
// disassembly.

struct sub_0000000140250970_Test
{
    void* pVTable;                                   // +0x00
    void* pGame;                                     // +0x08
    int nValue;                                      // +0x10
};

void sub_00000001402D2D80(void* pGame, int nValue, bool bArg1, bool bArg2);   // 0x00000001402D2D80
// iblis: differs 0x140250890 passes nullptr, nullptr; here the two flags are bools
void sub_00000001402D3900(void* pGame);   // 0x00000001402D3900

// 0x0000000140250970
void sub_0000000140250970(sub_0000000140250970_Test* pTest)
{
    const bool bFlag = true;
    sub_00000001402D2D80(pTest->pGame, pTest->nValue, bFlag, bFlag);
    sub_00000001402D3900(pTest->pGame);
}
