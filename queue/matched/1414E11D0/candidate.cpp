void sub_00000001414E36E8(void* pEnv);   // 0x00000001414E36E8
extern "C" void __longjmp_internal(void* pEnv, int nValue);

// 0x00000001414E11D0
void sub_00000001414E11D0(void* pEnv, int nValue)
{
    sub_00000001414E36E8(pEnv);
    __longjmp_internal(pEnv, nValue);
}
