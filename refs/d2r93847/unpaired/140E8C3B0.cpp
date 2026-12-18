struct sub_0000000140E8C3B0_Result;

void sub_0000000140E8CA20();   // 0x0000000140E8CA20
void sub_0000000140E7EFE0(sub_0000000140E8C3B0_Result* pResult, void* pArg, void (*pfCallback)());   // 0x0000000140E7EFE0

// 0x0000000140E8C3B0
sub_0000000140E8C3B0_Result* sub_0000000140E8C3B0(void* pUnused, sub_0000000140E8C3B0_Result* pResult, void* pArg)
{
    sub_0000000140E7EFE0(pResult, pArg, sub_0000000140E8CA20);
    return pResult;
}
