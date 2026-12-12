void sub_0000000141571D28(void* pEnv);   // 0x0000000141571D28
extern "C" void __longjmp_internal(void* pEnv, int nValue);

// 0x000000014156F810
void sub_000000014156F810(void* pEnv, int nValue)
{
    sub_0000000141571D28(pEnv);
    __longjmp_internal(pEnv, nValue);
}
