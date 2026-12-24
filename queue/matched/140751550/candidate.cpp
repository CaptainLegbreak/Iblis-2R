struct D2UnknownExceptionStrc { void* p0; void* p8; };
D2UnknownExceptionStrc* sub_0000000140751530(D2UnknownExceptionStrc* pThis);   // 0x0000000140751530
[[noreturn]] void sub_0000000140751460(void* pError);   // 0x0000000140751460

// 0x0000000140751550
[[noreturn]] void sub_0000000140751550()
{
    D2UnknownExceptionStrc error;
    sub_0000000140751460(((void*)sub_0000000140751530(&error)));
}
