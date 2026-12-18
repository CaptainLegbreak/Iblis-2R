// Runs 0x141BD65B0 on 0x141BD64B0's object with (pResult, pArg) and returns pResult. Written from the disassembly as a
// plain function with an explicit result pointer.

void* sub_0000000141BD64B0(void* pResult);   // 0x0000000141BD64B0
void sub_0000000141BD65B0(void* pObject, void* pResult, void* pArg);   // 0x0000000141BD65B0

// 0x0000000141BD6530
void* sub_0000000141BD6530(void* pResult, void* pArg)
{
    void* pObject = sub_0000000141BD64B0(pResult);
    sub_0000000141BD65B0(pObject, pResult, pArg);
    return pResult;
}
