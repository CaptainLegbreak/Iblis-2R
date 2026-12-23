struct Error_1407C2090 { void* p0; void* p8; };
void* sub_00000001407C2070(Error_1407C2090* pError);   // 0x00000001407C2070
[[noreturn]] void sub_00000001407C1FA0(void* pError);   // 0x00000001407C1FA0

// 0x00000001407C2090
[[noreturn]] void sub_00000001407C2090()
{
    Error_1407C2090 error;
    sub_00000001407C1FA0(sub_00000001407C2070(&error));
}
