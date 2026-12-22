extern "C" int __cdecl _set_new_mode(int nNewMode);
void __scrt_set_unhandled_exception_filter();   // 0x000000014156F190
int sub_0000000140087430();   // 0x0000000140087430

// 0x000000014156E4A4
void sub_000000014156E4A4()
{
    __scrt_set_unhandled_exception_filter();
    _set_new_mode(sub_0000000140087430());
}
