// D2R-only: runs the two steps on the same arguments. Written from the disassembly.

void sub_0000000140FD4400(void* pThis, void* pArg);   // 0x0000000140FD4400
void sub_0000000140FD42F0(void* pThis, void* pArg);   // 0x0000000140FD42F0

// 0x0000000140FD44E0
void sub_0000000140FD44E0(void* pThis, void* pArg)
{
    sub_0000000140FD4400(pThis, pArg);
    sub_0000000140FD42F0(pThis, pArg);
}
