// Builds an exception object from the argument on the stack (0x1419F1D20) and throws it (0x140174CB0, which does
// not return).

struct sub_00000001419F7570_Exception
{
    void* pData[2];
};

sub_00000001419F7570_Exception* sub_00000001419F1D20(sub_00000001419F7570_Exception* pException, void* pArg);   // 0x00000001419F1D20
[[noreturn]] void sub_0000000140174CB0(sub_00000001419F7570_Exception* pException);   // 0x0000000140174CB0

// 0x00000001419F7570
void sub_00000001419F7570(void* pArg)
{
    sub_00000001419F7570_Exception tException;
    sub_0000000140174CB0(sub_00000001419F1D20(&tException, pArg));
}
