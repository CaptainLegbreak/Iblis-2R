// D2R-only: runs the two steps on the same arguments. Written from the disassembly.

void sub_0000000140FE63A0(void* pThis, void* pArg);   // 0x0000000140FE63A0
void sub_0000000140FE6BF0(void* pThis, void* pArg);   // 0x0000000140FE6BF0

// 0x0000000140FE6BC0
void sub_0000000140FE6BC0(void* pThis, void* pArg)
{
    sub_0000000140FE63A0(pThis, pArg);
    sub_0000000140FE6BF0(pThis, pArg);
}
