struct D2UnknownExceptionStrc { void* p0; void* p8; };
D2UnknownExceptionStrc* sub_00000001407C2070(D2UnknownExceptionStrc* pThis);   // 0x00000001407C2070
[[noreturn]] void sub_00000001407C1FA0(void* pError);   // 0x00000001407C1FA0

// 0x00000001407C2090
[[noreturn]] void sub_00000001407C2090()
{
    D2UnknownExceptionStrc error;
    sub_00000001407C1FA0(((void*)sub_00000001407C2070(&error)));
}
