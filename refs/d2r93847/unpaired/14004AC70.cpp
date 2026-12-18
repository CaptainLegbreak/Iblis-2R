// A global's dynamic initializer, written as a plain function (match.py cannot mark the compiler's ??__E symbol):
// constructs the global (0x140A3FF60) and registers its destructor thunk (0x141C8A440) with atexit.

extern "C" int __cdecl atexit(void (__cdecl* pfCallback)());
void sub_0000000140A3FF60();   // 0x0000000140A3FF60
void __cdecl sub_0000000141C8A440();   // 0x0000000141C8A440

// 0x000000014004AC70
void sub_000000014004AC70()
{
    sub_0000000140A3FF60();
    atexit(sub_0000000141C8A440);
}
