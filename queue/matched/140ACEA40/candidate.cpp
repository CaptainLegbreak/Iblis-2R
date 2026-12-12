struct D2UnknownStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

void sub_0000000140AE3400(void* pOwner, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140AE3400

// 0x0000000140ACEA40
void sub_0000000140ACEA40(D2UnknownStrc* pThis, void* pArg1, void* pArg2, void* pArg4)
{
    sub_0000000140AE3400(pThis->p8, pArg1, pArg2, nullptr, pArg4);
}
