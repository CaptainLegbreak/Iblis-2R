// Forwarder: calls 0x140BF6A40 with the two arguments and the fixed values 8, 0, 3 and 1.0f. Written from the
// disassembly.

void sub_0000000140BF6A40(void* pFirst, void* pSecond, int nValue, int nFlags, int nMode, float fScale);   // 0x0000000140BF6A40

// 0x0000000140BF65B0
void sub_0000000140BF65B0(void* pFirst, void* pSecond)
{
    sub_0000000140BF6A40(pFirst, pSecond, 8, 0, 3, 1.0f);
}
