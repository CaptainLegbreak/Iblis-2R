// Runs 0x141BD67D0 on 0x141BD64B0's object with (pResult, pArg) and returns pResult. Written from the disassembly as a
// plain function with an explicit result pointer.

void* sub_0000000141BD64B0(void* pResult);   // 0x0000000141BD64B0
void sub_0000000141BD67D0(void* pObject, void* pResult, void* pArg);   // 0x0000000141BD67D0

// 0x0000000141BD6570
void* sub_0000000141BD6570(void* pResult, void* pArg)
{
    void* pObject = sub_0000000141BD64B0(pResult);
    sub_0000000141BD67D0(pObject, pResult, pArg);
    return pResult;
}
