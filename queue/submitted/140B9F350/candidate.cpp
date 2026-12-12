// Calls the function in the global pointer at 0x141997548 with the second argument.
typedef void (*sub_0000000140B9F350_Callback)(void* pValue);
extern sub_0000000140B9F350_Callback gpfn_0000000141997548;   // 0x0000000141997548
// iblis: differs 0x140B76800 calls the same pointer with no arguments

// 0x0000000140B9F350
void sub_0000000140B9F350(void* pUnused, void* pValue)
{
    return gpfn_0000000141997548(pValue);
}
