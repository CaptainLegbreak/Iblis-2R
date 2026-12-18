// Runs 0x140076CB0 and then 0x1413F4DC0(pArg) on the member at +0x50CC68. Written from the disassembly.

void sub_0000000140076CB0(void* pArg);   // 0x0000000140076CB0
void sub_00000001413F4DC0(void* pMember, void* pArg);   // 0x00000001413F4DC0

// 0x00000001413F8EC0
void sub_00000001413F8EC0(unsigned char* pObject, void* pArg)
{
    void* pMember = pObject + 0x50CC68;
    sub_0000000140076CB0(pMember);
    sub_00000001413F4DC0(pMember, pArg);
}
