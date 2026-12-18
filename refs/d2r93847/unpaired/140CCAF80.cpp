// Forwards its two arguments to 0x140CCB4D0 with a null third (tail call).

void sub_0000000140CCB4D0(void* pArg0, void* pArg1, void* pArg2);   // 0x0000000140CCB4D0

// 0x0000000140CCAF80
void sub_0000000140CCAF80(void* pArg0, void* pArg1)
{
    sub_0000000140CCB4D0(pArg0, pArg1, nullptr);
}
