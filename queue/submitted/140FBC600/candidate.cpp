void sub_0000000140FBC8F0(char* pThis);   // 0x0000000140FBC8F0
void sub_00000001407F3520(void* pMember);   // 0x00000001407F3520

// 0x0000000140FBC600
bool sub_0000000140FBC600(char* pThis)
{
    sub_0000000140FBC8F0(pThis);
    sub_00000001407F3520(pThis + 0x1B8);
    return true;
}
