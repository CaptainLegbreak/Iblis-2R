// Forwards (pArg, n) to 0x14092F390 and then to 0x140829DE0. Written from the disassembly.

void sub_000000014092F390(void* pArg, int nValue);   // 0x000000014092F390
void sub_0000000140829DE0(void* pArg, int nValue);   // 0x0000000140829DE0

// 0x0000000140914460
void sub_0000000140914460(void* pThis, void* pArg, int nValue)
{
    sub_000000014092F390(pArg, nValue);
    sub_0000000140829DE0(pArg, nValue);
}
