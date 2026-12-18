// Builds an exception object on the stack (0x140173BE0) and throws it (0x140174CB0, which does not return).

struct sub_0000000140174CF0_Exception
{
    void* pData[2];
};

sub_0000000140174CF0_Exception* sub_0000000140173BE0(sub_0000000140174CF0_Exception* pException);   // 0x0000000140173BE0
[[noreturn]] void sub_0000000140174CB0(sub_0000000140174CF0_Exception* pException);   // 0x0000000140174CB0

// 0x0000000140174CF0
void sub_0000000140174CF0()
{
    sub_0000000140174CF0_Exception tException;
    sub_0000000140174CB0(sub_0000000140173BE0(&tException));
}
