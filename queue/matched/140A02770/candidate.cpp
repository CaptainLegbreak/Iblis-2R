struct CodedInput_1411A7D50;
bool sub_0000000140A02670(CodedInput_1411A7D50* pInput);   // 0x0000000140A02670

// Forwards its second argument to sub_0000000140A02670 and ignores the first.

// 0x0000000140A02770
void sub_0000000140A02770(void* pThis, void* pArg)
{
    sub_0000000140A02670((CodedInput_1411A7D50*)pArg);
}
