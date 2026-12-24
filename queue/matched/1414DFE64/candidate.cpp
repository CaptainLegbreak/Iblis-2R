extern "C" int __cdecl _set_new_mode(int nNewMode);
void __scrt_set_unhandled_exception_filter();   // 0x00000001414E0B50
int sub_0000000140078600();   // 0x0000000140078600

// 0x00000001414DFE64
void sub_00000001414DFE64()
{
    __scrt_set_unhandled_exception_filter();
    _set_new_mode(sub_0000000140078600());
}
