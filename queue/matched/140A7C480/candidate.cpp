struct CodedInput_14122C5C0;
bool sub_0000000140A7C380(CodedInput_14122C5C0* pInput);   // 0x0000000140A7C380

// Forwards its second argument to sub_0000000140A7C380 and ignores the first.

// 0x0000000140A7C480
void sub_0000000140A7C480(void* pThis, void* pArg)
{
    sub_0000000140A7C380((CodedInput_14122C5C0*)pArg);
}
