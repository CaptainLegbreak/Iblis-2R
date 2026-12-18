// Raises the error for the current errno (0x14128A420 does not return).

extern "C" int* __cdecl _errno();
[[noreturn]] void sub_000000014128A420(const char* szText, int nError);   // 0x000000014128A420

// 0x000000014128A400
void sub_000000014128A400(const char* szText)
{
    sub_000000014128A420(szText, *_errno());
}
