// Ported by tools/clone_port.py from the verified 0x00000001407C2090 (sub_00000001407C2090): the same code once relocations are masked.
struct Error_1407C2090 { void* p0; void* p8; };
void* BadConversion_14132BD20(Error_1407C2090* pError);   // 0x000000014132BD20
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)
[[noreturn]] void sub_00000001407C1FA0(void* pError);   // 0x00000001407C1FA0
// iblis: differs ported from a verified twin with the same code (tools/clone_port.py)

// 0x000000014132BDE0
[[noreturn]] void sub_000000014132BDE0()
{
    Error_1407C2090 error;
    sub_00000001407C1FA0(BadConversion_14132BD20(&error));
}
