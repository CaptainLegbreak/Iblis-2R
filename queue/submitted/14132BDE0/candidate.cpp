struct Tmp_14132BDE0 { void* a; void* b; };

void* sub_000000014132BD20(Tmp_14132BDE0* p); // 0x000000014132BD20
[[noreturn]] void sub_00000001407C1FA0(void* pError); // 0x00000001407C1FA0

// 0x000000014132BDE0
[[noreturn]] void sub_000000014132BDE0()
{
    Tmp_14132BDE0 tmp;
    sub_00000001407C1FA0(sub_000000014132BD20(&tmp));
}
