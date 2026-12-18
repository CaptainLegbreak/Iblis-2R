// Forwarder: calls 0x140E24A30 on the settings block 0x140E21140 returns with the third argument and the value the
// fourth points to. Written from the disassembly.

unsigned char* sub_0000000140E21140();   // 0x0000000140E21140
void sub_0000000140E24A30(unsigned char* pBlock, void* pThird, void* pValue);   // 0x0000000140E24A30

// 0x0000000140D6CAE0
void sub_0000000140D6CAE0(void* pFirst, void* pSecond, void* pThird, void** ppValue)
{
    void* pValue = *ppValue;
    unsigned char* pBlock = sub_0000000140E21140();
    sub_0000000140E24A30(pBlock, pThird, pValue);
}
