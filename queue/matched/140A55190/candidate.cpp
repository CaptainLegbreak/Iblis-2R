struct D2UnknownStrc
{
    void* p0;                               // 0x00
    void* p8;                               // 0x08
};

void sub_0000000140A6B7F0(void* pOwner, void* pArg1, void* pArg2, void* pArg3, void* pArg4);   // 0x0000000140A6B7F0

// 0x0000000140A55190
void sub_0000000140A55190(D2UnknownStrc* pThis, void* pArg1, void* pArg2, void* pArg4)
{
    sub_0000000140A6B7F0(pThis->p8, pArg1, pArg2, nullptr, pArg4);
}
