void* sub_0000000141134F60(void* pArg0, void* pArg1, void* pArg2, int nMode, void* pArg4);   // 0x0000000141134F60
// iblis: differs the fourth argument is a small mode number here (mov r9d,1); 0x141136EE0 passes 0 there as a pointer

// 0x0000000141136EB0
void* sub_0000000141136EB0(void* pArg1, void* pArg2, void* pArg4)
{
    return sub_0000000141134F60(nullptr, pArg1, pArg2, 1, pArg4);
}
