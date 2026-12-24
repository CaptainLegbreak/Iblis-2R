// Calls the function in the global pointer at 0x1418A86E8 with the second argument.
typedef void (*FreeFunc)(void* pValue);
extern FreeFunc gpfn_00000001418A86E8;   // 0x00000001418A86E8

// 0x0000000140B253E0
void sub_0000000140B253E0(void* pUnused, void* pValue)
{
    return gpfn_00000001418A86E8(pValue);
}
